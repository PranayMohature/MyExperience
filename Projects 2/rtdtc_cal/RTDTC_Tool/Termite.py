import serial
import time
import random
from serial.tools import list_ports

class TCDeviceEmulator:
    def __init__(self, port_name, product_type, total_channels):
        self.port_name = port_name
        self.serial = None
        self.product_type = product_type  # 0x08=2A4TC, 0x02=2TC, 0x03=6TC
        self.total_channels = total_channels
        self.cjt1_value = 2000
        self.cjt2_value = 1950  # For 2TC/6TC models
        self.sequence = 0
        
        # Initialize channel values based on product type
        self.channel_banks = {
            0: [2000 + i * 100 for i in range(8)],  # CH0-CH7
            1: [2050 + i * 100 for i in range(8)]   # CH8-CH15
        }
        
        # Calibration data for all thermocouple types
        self.calibration_data = {
            'offset': [1000 + i * 100 for i in range(16)],  # Offset values
            'gain': [1500 + i * 100 for i in range(16)]     # Gain values
        }
        
        # Product type names for logging
        self.product_names = {
            0x08: "2A4TC",
            0x02: "2TC", 
            0x03: "6TC"
        }

    def open(self):
        try:
            self.serial = serial.Serial(
                port=self.port_name,
                baudrate=38400,
                parity=serial.PARITY_EVEN,
                stopbits=serial.STOPBITS_ONE,
                bytesize=serial.EIGHTBITS,
                timeout=1
            )
            print(f"Opened {self.port_name} at 38400 baud, EVEN parity")
            print(f"Emulating: {self.product_names[self.product_type]} with {self.total_channels} channels")
            return True
        except serial.SerialException as e:
            print(f"Failed to open {self.port_name}: {e}")
            return False

    def calculate_checksum(self, data):
        return sum(byte for byte in data) & 0xFF

    def generate_attach_response(self):
        """Generate Attach response according to protocol table"""
        # Protocol: [Error, OSVersion, ProductType, TotalChannels]
        return bytes([0xAA, 0x19, self.product_type, self.total_channels])

    def generate_calibration_status_response(self):
        """Generate Calibration Status response - all permissions enabled"""
        # Protocol: [Error, Reserved, Status_LSB, Status_MSB]
        status = 0x03FF  
        return bytes([0xAA, 0x00, status & 0xFF, (status >> 8) & 0xFF])

    def generate_cal_read_response(self, func_type, channel):
        """Generate Calibration Read response for Offset/Gain values"""
        # Protocol: [Error, Reserved] + 8 thermocouple values (2 bytes each)
        response = bytearray([0xAA, 0x00])
        
        cal_type = 'offset' if func_type == 0x01 else 'gain'
        
        # Generate values for ALL 8 thermocouple types (J,K,T,E,N,B,R,S)
        for i in range(8):
            # Use appropriate base value based on thermocouple type and gain factors
            base_values = {
                0: 1000,  # J - G=32
                1: 1100,  # K - G=32  
                2: 1200,  # T - G=128
                3: 1300,  # E - G=32
                4: 1400,  # N - G=64
                5: 1500,  # B - G=128
                6: 1600,  # R - G=128
                7: 1700   # S - G=128
            }
            
            base_val = base_values[i]
            # Add some channel-specific variation
            channel_effect = channel * 10 if channel < self.total_channels else 0
            val = base_val + channel_effect + random.randint(-20, 20)
            
            # Ensure value stays in 16-bit range
            val = max(0, min(65535, val))
            
            response.extend([(val >> 8) & 0xFF, val & 0xFF])
        
        return bytes(response)

    def generate_adc_response(self, func_type):
        """Generate ADC response for various reading types"""
        # Update values with small random fluctuations
        self.cjt1_value += random.randint(-10, 10)
        self.cjt2_value += random.randint(-10, 10)
        
        # Protocol for CJT responses: [Error, Reserved, Value_High, Value_Low]
        if func_type in [0, 1, 6, 7, 8]:
            response = bytearray([0xAA, 0x00])
            
            if func_type == 0:  # CJT1 Raw
                val = max(1500, min(3000, self.cjt1_value))
                print(f"  -> CJT1 Raw: {val}")
                
            elif func_type == 1:  # CJT1 Calibrated
                val = max(1500, min(3000, self.cjt1_value + 50))
                print(f"  -> CJT1 Calibrated: {val}")
                
            elif func_type == 6:  # CJT2 Raw (NEW for 2TC/6TC)
                if self.product_type in [0x02, 0x03]:
                    val = max(1400, min(2900, self.cjt2_value))
                    print(f"  -> CJT2 Raw: {val}")
                else:
                    val = 0  # 2A4TC doesn't have CJT2
                    
            elif func_type == 7:  # CJT2 Calibrated (NEW for 2TC/6TC)
                if self.product_type in [0x02, 0x03]:
                    val = max(1400, min(2900, self.cjt2_value + 45))
                    print(f"  -> CJT2 Calibrated: {val}")
                else:
                    val = 0
                    
            elif func_type == 8:  # CJT Difference (NEW for 2TC/6TC)
                if self.product_type in [0x02, 0x03]:
                    val = abs(self.cjt1_value - self.cjt2_value)
                    print(f"  -> CJT Difference: {val} (CJT1={self.cjt1_value}, CJT2={self.cjt2_value})")
                else:
                    val = 0
            
            response.extend([(val >> 8) & 0xFF, val & 0xFF])
            return bytes(response)
        
        else:  # Channel readings
            # Protocol: [Error, ChannelOffset] + 8 channel values
            response = bytearray([0xAA, 0x00])  # Channel offset always 0 for bank 0
            
            bank = 0 if func_type in [2, 3] else 1
            is_calibrated = func_type % 2 == 1
            
            # Determine active channels in this bank
            if bank == 0:
                active_channels = min(8, self.total_channels)
                bank_name = "CH0-CH7"
            else:
                active_channels = max(0, self.total_channels - 8)
                bank_name = "CH8-CH15"
            
            print(f"  -> {bank_name} {'Calibrated' if is_calibrated else 'Raw'}: {active_channels} active channels")
            
            # Generate values for all 8 positions in the bank
            for i in range(8):
                if i < active_channels:
                    channel_num = bank * 8 + i
                    base_val = self.channel_banks[bank][i] if i < len(self.channel_banks[bank]) else 2000
                    val = base_val + random.randint(-50, 50) + (50 if is_calibrated else 0)
                    val = max(0, min(65535, val))
                    print(f"     CH{channel_num}: {val}")
                else:
                    val = 0  # Padding for unused channels
                
                response.extend([(val >> 8) & 0xFF, val & 0xFF])
            
            return bytes(response)

    def process_command(self, data):
        """Process incoming command and generate appropriate response"""
        if len(data) < 3:
            return None
            
        cmd = data[0]
        seq = data[1]
        payload_len = data[2]
        
        # Validate checksum
        if self.calculate_checksum(data[:-1]) != data[-1]:
            print(f"  ❌ Checksum error in: {data.hex(' ').upper()}")
            return bytes([0x55])  # NACK
        
        # Parse command parameters based on command type
        func_type = 0x00
        channel = 0x00
        
        if cmd == 0x05:  # Attach
            func_type = 0x00
            channel = 0x00
            print(f"📡 ATTACH command received")
            
        elif cmd == 0x0D:  # Calibration
            if len(data) < 6:
                return None
            func_type = data[3]
            channel_byte = data[4]
            cal_type_byte = data[5] if len(data) > 5 else 0xFF
            
            # Handle channel conversion (1-based in command, 0-based in processing)
            if func_type in [0x01, 0x02]:  # Offset/Gain read
                channel = max(0, channel_byte - 1)  # Convert to 0-based
            else:
                channel = channel_byte
                
            func_names = {
                0x00: "Cal Status Read",
                0x01: "Offset Read", 
                0x02: "Gain Read",
                0x03: "Value Write"
            }
            print(f"🔧 CALIBRATION: {func_names.get(func_type, 'Unknown')}, Channel: {channel}")
            
        elif cmd == 0x08:  # ADC Read
            if len(data) < 4:
                return None
            func_type = data[3]
            channel = 0x00
            
            func_names = {
                0: "CJT1 Raw",
                1: "CJT1 Cal", 
                2: "CH0-7 Raw",
                3: "CH0-7 Cal",
                4: "CH8-15 Raw",
                5: "CH8-15 Cal",
                6: "CJT2 Raw",     # NEW
                7: "CJT2 Cal",     # NEW
                8: "CJT Diff"      # NEW
            }
            print(f"📊 ADC READ: {func_names.get(func_type, 'Unknown')}")
            
        else:
            print(f"❓ Unknown command: 0x{cmd:02X}")
            return None
        
        # Generate appropriate response
        if cmd == 0x05:  # Attach
            response = self.generate_attach_response()
        elif cmd == 0x0D:  # Calibration
            if func_type == 0x00:
                response = self.generate_calibration_status_response()
            elif func_type in [0x01, 0x02]:
                response = self.generate_cal_read_response(func_type, channel)
            else:  # Write command
                response = bytes([0xAA])  # Simple ACK for writes
        elif cmd == 0x08:  # ADC Read
            response = self.generate_adc_response(func_type)
        else:
            response = None
            
        return response

    def run(self):
        """Main emulator loop"""
        print(f"🚀 Starting {self.product_names[self.product_type]} emulator on {self.port_name}")
        print(f"   Channels: {self.total_channels}, Product ID: 0x{self.product_type:02X}")
        print("   Waiting for commands...")
        
        while True:
            if self.serial.in_waiting:
                data = self.serial.read(self.serial.in_waiting)
                hex_data = data.hex(' ').upper()
                print(f"\n⬇️ RECEIVED: [{hex_data}] (Length: {len(data)} bytes)")
                
                response = self.process_command(data)
                
                if response:
                    time.sleep(0.01)  # Small delay to simulate processing
                    self.serial.write(response)
                    self.serial.flush()  # Ensure immediate transmission
                    hex_response = response.hex(' ').upper()
                    print(f"⬆️ SENT: [{hex_response}] (Length: {len(response)} bytes)")
                else:
                    print("  ⚠️ No response generated")
            
            time.sleep(0.01)

def select_emulator_mode():
    """Let user select which device to emulate"""
    print("🔧 TC Device Emulator - Select Product Type:")
    print("1. 2A4TC (8 channels, Product ID: 0x08)")
    print("2. 2TC (2 channels, Product ID: 0x02)") 
    print("3. 6TC (6 channels, Product ID: 0x03)")
    
    while True:
        choice = input("Select (1-3): ").strip()
        if choice == '1':
            return (0x08, 8, "COM2")  # 2A4TC
        elif choice == '2':
            return (0x02, 2, "COM2")  # 2TC
        elif choice == '3':
            return (0x03, 6, "COM2")  # 6TC
        else:
            print("Invalid choice. Please select 1, 2, or 3.")

if __name__ == "__main__":
    # Let user select which device to emulate
    product_type, channels, default_port = select_emulator_mode()
    
    port_name = input(f"Enter COM port [{default_port}]: ").strip() or default_port
    
    emulator = TCDeviceEmulator(port_name, product_type, channels)
    if emulator.open():
        try:
            emulator.run()
        except KeyboardInterrupt:
            print("\n🛑 Stopping emulator...")
        finally:
            emulator.serial.close()
            print("✅ Emulator closed")