#!/usr/bin/env python3
"""
Version Manager GUI - Admin Tool with graphical interface
Enhanced with menubar, better connection handling, and improved UI
"""

import tkinter as tk
from tkinter import ttk, filedialog, messagebox, scrolledtext
import json
import requests
import os
import tempfile
import threading
from version_manager import VersionManager

class VersionManagerGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("Version Manager - Admin Tool")
        self.root.geometry("1000x700")
        
        self.manager = VersionManager()
        self.current_version_data = None
        self.is_connected = False
        self.operation_in_progress = False
        
        # Load saved server URL
        self.load_server_url()
        
        self.create_menubar()
        self.create_widgets()
        
        # Auto-test connection on startup
        self.auto_test_connection()
    
    def load_server_url(self):
        """Load server URL from APPDATA"""
        try:
            appdata_dir = os.getenv('APPDATA')
            if appdata_dir:
                config_dir = os.path.join(appdata_dir, 'VersionManager')
                os.makedirs(config_dir, exist_ok=True)
                config_file = os.path.join(config_dir, 'config.json')
                
                if os.path.exists(config_file):
                    with open(config_file, 'r') as f:
                        config = json.load(f)
                        self.saved_server_url = config.get('server_url', 'http://47.237.6.225:3333')
                else:
                    self.saved_server_url = 'http://47.237.6.225:3333'
            else:
                self.saved_server_url = 'http://47.237.6.225:3333'
        except:
            self.saved_server_url = 'http://47.237.6.225:3333'
    
    def save_server_url(self):
        """Save server URL to APPDATA"""
        try:
            appdata_dir = os.getenv('APPDATA')
            if appdata_dir:
                config_dir = os.path.join(appdata_dir, 'VersionManager')
                os.makedirs(config_dir, exist_ok=True)
                config_file = os.path.join(config_dir, 'config.json')
                
                config = {
                    'server_url': self.server_url.get()
                }
                
                with open(config_file, 'w') as f:
                    json.dump(config, f, indent=2)
        except Exception as e:
            print(f"Failed to save config: {e}")
    
    def create_menubar(self):
        """Create menu bar"""
        menubar = tk.Menu(self.root)
        self.root.config(menu=menubar)
        
        # File menu
        file_menu = tk.Menu(menubar, tearoff=0)
        menubar.add_cascade(label="File", menu=file_menu)
        file_menu.add_command(label="Exit", command=self.root.quit)
        
        # Server menu
        server_menu = tk.Menu(menubar, tearoff=0)
        menubar.add_cascade(label="Server", menu=server_menu)
        server_menu.add_command(label="Test Connection", command=self.test_connection)
        server_menu.add_command(label="Test & Download Data", command=self.test_and_download)
        server_menu.add_command(label="Upload Data", command=self.start_upload_changes)
        server_menu.add_separator()
        # server_menu.add_command(label="Clear Table", command=self.clear_table)
    
    def create_widgets(self):
        # Main frame
        main_frame = ttk.Frame(self.root, padding="10")
        main_frame.pack(fill=tk.BOTH, expand=True)
        
        # Server configuration at the top
        server_frame = ttk.LabelFrame(main_frame, text="Server Configuration", padding="5")
        server_frame.grid(row=0, column=0, columnspan=2, sticky=(tk.W, tk.E), pady=5)
        
        # Server URL row
        url_frame = ttk.Frame(server_frame)
        url_frame.grid(row=0, column=0, columnspan=3, sticky=(tk.W, tk.E), pady=2)
        
        ttk.Label(url_frame, text="Server URL:").pack(side=tk.LEFT)
        self.server_url = tk.StringVar(value=self.saved_server_url)
        server_entry = ttk.Entry(url_frame, textvariable=self.server_url, width=60)
        server_entry.pack(side=tk.LEFT, padx=5, fill=tk.X, expand=True)
        
        # Buttons row - Download & Edit integrated with Test Connection
        button_frame = ttk.Frame(server_frame)
        button_frame.grid(row=1, column=0, columnspan=3, sticky=(tk.W, tk.E), pady=2)
        
        self.test_btn = ttk.Button(button_frame, text="Download & Edit", 
                                  command=self.test_and_download)
        self.test_btn.pack(side=tk.LEFT, padx=2)
        
        # Status and progress row
        status_frame = ttk.Frame(server_frame)
        status_frame.grid(row=2, column=0, columnspan=3, sticky=(tk.W, tk.E), pady=2)
        
        self.connection_status = ttk.Label(status_frame, text="⏳ Testing connection...", foreground="blue")
        self.connection_status.pack(side=tk.LEFT)
        
        self.progress = ttk.Progressbar(status_frame, mode='indeterminate')
        self.progress.pack(side=tk.RIGHT, fill=tk.X, expand=True, padx=(10, 0))
        
        # Configure server frame grid
        server_frame.columnconfigure(0, weight=1)
        
        # Table Editor Section
        table_frame = ttk.LabelFrame(main_frame, text="Version Data Editor", padding="5")
        table_frame.grid(row=1, column=0, columnspan=2, sticky=(tk.W, tk.E, tk.N, tk.S), pady=5)
        
        # Create treeview (table) with editable columns - ADD PRODUCT_ID
        columns = ('Product ID', 'Product', 'Major', 'Minor', 'Patch', 'Link')
        self.tree = ttk.Treeview(table_frame, columns=columns, show='headings', height=15)
        
        # Define headings
        self.tree.heading('Product ID', text='Product ID')
        self.tree.heading('Product', text='Product Name')
        self.tree.heading('Major', text='Major')
        self.tree.heading('Minor', text='Minor')
        self.tree.heading('Patch', text='Patch')
        self.tree.heading('Link', text='Download Link')
        
        # Set column widths
        self.tree.column('Product ID', width=50)
        self.tree.column('Product', width=150)
        self.tree.column('Major', width=60)
        self.tree.column('Minor', width=60)
        self.tree.column('Patch', width=60)
        self.tree.column('Link', width=400)
        
        # Scrollbars
        v_scroll = ttk.Scrollbar(table_frame, orient=tk.VERTICAL, command=self.tree.yview)
        h_scroll = ttk.Scrollbar(table_frame, orient=tk.HORIZONTAL, command=self.tree.xview)
        self.tree.configure(yscrollcommand=v_scroll.set, xscrollcommand=h_scroll.set)
        
        # Pack tree and scrollbars
        self.tree.grid(row=0, column=0, sticky='nsew')
        v_scroll.grid(row=0, column=1, sticky='ns')
        h_scroll.grid(row=1, column=0, sticky='ew')
        
        # Configure grid weights for table frame
        table_frame.columnconfigure(0, weight=1)
        table_frame.rowconfigure(0, weight=1)
        
         
        # Table control buttons
        table_button_frame = ttk.Frame(table_frame)
        table_button_frame.grid(row=2, column=0, columnspan=2, sticky=(tk.W, tk.E), pady=5)
        
        ttk.Button(table_button_frame, text="Add New Row", 
                  command=self.add_empty_row).pack(side=tk.LEFT, padx=2)
        ttk.Button(table_button_frame, text="Delete Selected", 
                  command=self.delete_row).pack(side=tk.LEFT, padx=2)
        
        self.upload_btn = ttk.Button(table_button_frame, text="Upload Changes", 
                                    command=self.start_upload_changes)
        self.upload_btn.pack(side=tk.RIGHT, padx=2)
        # ttk.Button(table_button_frame, text="Clear Table", 
        #           command=self.clear_table).pack(side=tk.LEFT, padx=2)
        
        # Log/Status area
        log_frame = ttk.LabelFrame(main_frame, text="Log", padding="5")
        log_frame.grid(row=2, column=0, columnspan=2, sticky=(tk.W, tk.E, tk.N, tk.S), pady=5)
        
        self.log_text = scrolledtext.ScrolledText(log_frame, height=10, width=70)
        self.log_text.grid(row=0, column=0, sticky=(tk.W, tk.E, tk.N, tk.S))
        
        # Configure grid weights for main window
        self.root.columnconfigure(0, weight=1)
        self.root.rowconfigure(0, weight=1)
        main_frame.columnconfigure(0, weight=1)
        main_frame.rowconfigure(1, weight=1)  # Table frame expands
        main_frame.rowconfigure(2, weight=1)  # Log frame expands
        log_frame.columnconfigure(0, weight=1)
        log_frame.rowconfigure(0, weight=1)
        
        # Setup inline editing
        self.setup_inline_editing()
        
        # Start with empty table
        self.clear_table()
        
        # Initially disable action buttons until connection is tested
        self.set_buttons_state(False)
    
    def setup_inline_editing(self):
        """Setup double-click and focus-out for inline editing"""
        self.editing_item = None
        self.editing_column = None
        self.entry_widget = None
        
        # Bind double-click to start editing
        self.tree.bind('<Double-1>', self.start_edit)
        
        # Bind focus out to save editing
        self.tree.bind('<FocusOut>', self.cancel_edit)
        self.tree.bind('<Escape>', self.cancel_edit)
        self.tree.bind('<Return>', self.save_edit)
    
    def set_buttons_state(self, enabled):
        """Enable or disable action buttons"""
        state = "normal" if enabled else "disabled"
        self.upload_btn.config(state=state)
    
    def start_edit(self, event):
        """Start inline editing of cell"""
        # Cancel any existing edit first
        self.cancel_edit()
        
        # Identify the item and column
        item = self.tree.identify_row(event.y)
        column = self.tree.identify_column(event.x)
        
        if not item or not column or column == '#0':
            return
        
        # Get column index and current value
        col_index = int(column[1:]) - 1
        current_value = self.tree.item(item, 'values')[col_index]
        
        # Get column bounding box
        bbox = self.tree.bbox(item, column)
        if not bbox:
            return
        
         # Create entry widget
        self.entry_widget = ttk.Entry(self.tree)
        self.entry_widget.place(x=bbox[0], y=bbox[1], width=bbox[2], height=bbox[3])
        self.entry_widget.insert(0, str(current_value))
        self.entry_widget.select_range(0, tk.END)
        self.entry_widget.focus_set()
        
        # Store editing context
        self.editing_item = item
        self.editing_column = col_index
        
        # Bind events
        self.entry_widget.bind('<Return>', self.finish_edit)
        self.entry_widget.bind('<Escape>', self.cancel_edit)
        self.entry_widget.bind('<FocusOut>', lambda e: self.finish_edit())
        
        # Prevent the double-click from selecting text in tree
        return "break"
    
    def finish_edit(self, event=None):
        """Finish editing and save the value"""
        if not self.editing_item or not self.entry_widget:
            return
        
        new_value = self.entry_widget.get()
        
        # Get current values
        current_values = list(self.tree.item(self.editing_item, 'values'))
        
        # Temporarily unbind focus events to prevent recursion
        if self.entry_widget:
            self.entry_widget.unbind('<FocusOut>')
        
        # Validate based on column type
        col_index = self.editing_column
        validation_passed = True
        
        if col_index == 0:  # Product ID column
            try:
                product_id = int(new_value)
                # Check for duplicate product_id
                for item in self.tree.get_children():
                    if item != self.editing_item:
                        values = self.tree.item(item, 'values')
                        if values and len(values) > 0 and int(values[0]) == product_id:
                            messagebox.showerror("Error", f"Product ID {product_id} already exists!")
                            validation_passed = False
                            break
            except ValueError:
                messagebox.showerror("Error", "Product ID must be an integer!")
                validation_passed = False
                
        elif col_index == 1:  # Product Name column
            # Check for duplicate product names
            for item in self.tree.get_children():
                if item != self.editing_item:
                    values = self.tree.item(item, 'values')
                    if values and len(values) > 1 and values[1] == new_value:
                        messagebox.showerror("Error", f"Product name '{new_value}' already exists!")
                        validation_passed = False
                        break
                        
        elif col_index in [2, 3, 4]:  # Major, Minor, Patch columns
            try:
                int(new_value)
            except ValueError:
                messagebox.showerror("Error", "Version numbers must be integers!")
                validation_passed = False
        
        # Re-bind focus events if validation failed
        if not validation_passed and self.entry_widget:
            self.entry_widget.bind('<FocusOut>', lambda e: self.finish_edit())
            # Keep the entry widget focused so user can correct the error
            self.entry_widget.focus_set()
            return
        
        # If validation passed, update the value and clean up
        if validation_passed:
            current_values[col_index] = new_value
            self.tree.item(self.editing_item, values=current_values)
            self.cancel_edit()
            
    def cancel_edit(self, event=None):
        """Cancel the current edit"""
        if self.entry_widget:
            self.entry_widget.destroy()
            self.entry_widget = None
        self.editing_item = None
        self.editing_column = None
    
    def save_edit(self, event=None):
        """Save edit on Return key"""
        self.finish_edit()
    
    def add_empty_row(self):
        """Add a new empty row to the table"""
        # Find the next available product_id
        existing_ids = set()
        for item in self.tree.get_children():
            values = self.tree.item(item, 'values')
            if values and len(values) > 0:
                try:
                    existing_ids.add(int(values[0]))
                except (ValueError, IndexError):
                    pass
        
        # Find the next available ID
        next_id = 0
        while next_id in existing_ids:
            next_id += 1
        
        self.tree.insert('', tk.END, values=(next_id, "New Product", "1", "0", "0", "http://"))
        # Auto-select the new row
        new_item = self.tree.get_children()[-1]
        self.tree.selection_set(new_item)
        self.tree.focus(new_item)
    
    def delete_row(self):
        """Delete selected row"""
        selection = self.tree.selection()
        if not selection:
            messagebox.showwarning("Warning", "Please select a row to delete")
            return
        
        if messagebox.askyesno("Confirm Delete", "Are you sure you want to delete the selected product?"):
            for item in selection:
                self.tree.delete(item)
    
    def clear_table(self):
        """Clear all data from the table"""
        for item in self.tree.get_children():
            self.tree.delete(item)
    
    def populate_table(self, version_data):
        """Populate table with version data"""
        self.clear_table()
        self.current_version_data = version_data
        
        for product_info in version_data.get('version_info', []):
            version = product_info.get('latest_version', {})
            self.tree.insert('', tk.END, values=(
                product_info.get('product_id', 0),  # Product ID
                product_info.get('product', ''),    # Product Name
                version.get('major', 0),           # Major version
                version.get('minor', 0),           # Minor version
                version.get('patch', 0),           # Patch version
                product_info.get('link', '')       # Download link
            ))
    
    def convert_table_to_json(self):
        """Convert table data back to JSON format"""
        version_info = []
        
        for item in self.tree.get_children():
            product_id, product, major, minor, patch, link = self.tree.item(item, 'values')
            
            # Skip empty rows (only product name filled)
            if not product or product == "New Product":
                continue
            
            try:
                version_info.append({
                    "product_id": int(product_id),
                    "product": product,
                    "latest_version": {
                        "major": int(major),
                        "minor": int(minor),
                        "patch": int(patch)
                    },
                    "link": link
                })
            except ValueError as e:
                print(f"Warning: Skipping invalid row {item}: {e}")
                continue
        
        return {"version_info": version_info}
    
    def update_connection_status(self, connected, message=""):
        """Update connection status display"""
        self.is_connected = connected
        if connected:
            self.connection_status.config(text="✅ Connected " + message, foreground="green")
            self.set_buttons_state(True)
        else:
            self.connection_status.config(text="❌ Not Connected " + message, foreground="red")
            self.set_buttons_state(False)
    
    def log_message(self, message):
        """Add message to log"""
        self.log_text.insert(tk.END, message + "\n")
        self.log_text.see(tk.END)
        self.root.update()
    
    def start_operation(self):
        """Start an operation with progress indication"""
        self.operation_in_progress = True
        self.progress.start()
        self.root.config(cursor="watch")
        self.set_buttons_state(False)
        self.test_btn.config(state="disabled")
    
    def end_operation(self):
        """End an operation"""
        self.operation_in_progress = False
        self.progress.stop()
        self.root.config(cursor="")
        self.test_btn.config(state="normal")
        # Only enable action buttons if connected
        self.set_buttons_state(self.is_connected)
    
    def auto_test_connection(self):
        """Auto-test connection on startup"""
        def auto_test():
            self.start_operation()
            self.manager.server_url = self.server_url.get()
            
            try:
                self.root.after(0, lambda: self.log_message("Auto-testing connection..."))
                self.root.after(0, lambda: self.update_connection_status(False, "(testing...)"))
                
                if self.manager.test_connection():
                    self.root.after(0, lambda: self.update_connection_status(True, "(auto-connected)"))
                    self.root.after(0, lambda: self.log_message("✓ Auto-connection successful!"))
                    self.root.after(0, self.save_server_url)
                else:
                    self.root.after(0, lambda: self.update_connection_status(False, "(auto-connect failed)"))
                    self.root.after(0, lambda: self.log_message("✗ Auto-connection failed"))
            except Exception as e:
                error_msg = str(e)
                self.root.after(0, lambda: self.update_connection_status(False, f"(error: {error_msg})"))
                self.root.after(0, lambda: self.log_message(f"✗ Auto-connection error: {error_msg}"))
            finally:
                self.root.after(0, self.end_operation)
        
        # Start auto-test after a short delay to let UI initialize
        self.root.after(1000, lambda: threading.Thread(target=auto_test, daemon=True).start())
    
    def test_and_download(self):
        """Test connection and download data in one operation"""
        def test_and_download_thread():
            self.start_operation()
            self.manager.server_url = self.server_url.get()
            
            try:
                self.root.after(0, lambda: self.log_message("Testing connection and downloading data..."))
                self.root.after(0, lambda: self.update_connection_status(False, "(testing & downloading...)"))
                
                # Test connection first
                if not self.manager.test_connection():
                    self.root.after(0, lambda: self.update_connection_status(False, "(connection failed)"))
                    self.root.after(0, lambda: self.log_message("✗ Cannot connect to server"))
                    self.root.after(0, lambda: messagebox.showerror("Error", "Cannot connect to server!"))
                    return
                
                # Connection successful, now download data
                self.root.after(0, lambda: self.log_message("✓ Connection successful, downloading data..."))
                
                # Use temporary file for download
                temp_file = tempfile.NamedTemporaryFile(mode='w', suffix='.json', delete=False)
                temp_file.close()
                
                # Try encrypted download first
                success = self.manager.download_config(temp_file.name, encrypt=True)
                
                if success:
                    # Read the downloaded data
                    with open(temp_file.name, 'r', encoding='utf-8') as f:
                        version_data = json.load(f)
                    
                    self.root.after(0, lambda: self.populate_table(version_data))
                    self.root.after(0, lambda: self.update_connection_status(True, ""))
                    self.root.after(0, lambda: self.log_message("✓ Configuration downloaded successfully"))
                    self.root.after(0, self.save_server_url)
                    
                else:
                    self.root.after(0, lambda: self.update_connection_status(True, "(download failed)"))
                    self.root.after(0, lambda: self.log_message("✗ Download failed"))
                    self.root.after(0, lambda: messagebox.showerror("Error", "Download failed!"))
                
                # Clean up temp file
                if os.path.exists(temp_file.name):
                    os.unlink(temp_file.name)
                    
            except requests.exceptions.Timeout:
                self.root.after(0, lambda: self.update_connection_status(False, "(timeout)"))
                self.root.after(0, lambda: self.log_message("✗ Connection timeout - server not responding"))
                self.root.after(0, lambda: messagebox.showerror("Error", "Connection timeout - server not responding!"))
            except requests.exceptions.ConnectionError:
                self.root.after(0, lambda: self.update_connection_status(False, "(network error)"))
                self.root.after(0, lambda: self.log_message("✗ Network error - check server URL and network"))
                self.root.after(0, lambda: messagebox.showerror("Error", "Network error - check server URL and network connection!"))
            except Exception as e:
                error_msg = str(e)
                self.root.after(0, lambda: self.update_connection_status(False, f"(error: {error_msg})"))
                self.root.after(0, lambda: self.log_message(f"✗ Connection error: {error_msg}"))
                self.root.after(0, lambda: messagebox.showerror("Error", f"Connection error: {error_msg}"))
            finally:
                self.root.after(0, self.end_operation)
        
        threading.Thread(target=test_and_download_thread, daemon=True).start()
    
    def test_connection(self):
        """Test server connection only"""
        def test_thread():
            self.start_operation()
            self.manager.server_url = self.server_url.get()
            
            try:
                self.root.after(0, lambda: self.log_message("Testing server connection..."))
                self.root.after(0, lambda: self.update_connection_status(False, "(testing...)"))
                
                if self.manager.test_connection():
                    self.root.after(0, lambda: self.update_connection_status(True, ""))
                    self.root.after(0, lambda: self.log_message("✓ Server connection successful!"))
                    self.root.after(0, self.save_server_url)
                else:
                    self.root.after(0, lambda: self.update_connection_status(False, "(connection failed)"))
                    self.root.after(0, lambda: self.log_message("✗ Cannot connect to server"))
            except Exception as e:
                error_msg = str(e)
                self.root.after(0, lambda: self.update_connection_status(False, f"(error: {error_msg})"))
                self.root.after(0, lambda: self.log_message(f"✗ Connection error: {error_msg}"))
            finally:
                self.root.after(0, self.end_operation)
        
        threading.Thread(target=test_thread, daemon=True).start()
    
    def start_upload_changes(self):
        """Start upload operation in a separate thread"""
        def upload_thread():
            self.start_operation()
            self.manager.server_url = self.server_url.get()
            
            try:
                self.root.after(0, lambda: self.log_message("Uploading configuration..."))
                
                # Convert table to JSON
                version_data = self.convert_table_to_json()
                
                if not version_data.get('version_info'):
                    self.root.after(0, lambda: messagebox.showwarning("Warning", "No data to upload!"))
                    return
                
                # Use temporary file for upload
                temp_file = tempfile.NamedTemporaryFile(mode='w', suffix='.json', delete=False)
                json.dump(version_data, temp_file, indent=2)
                temp_file.close()
                
                success = self.manager.upload_config(temp_file.name, encrypt=True)
                
                if success:
                    self.root.after(0, lambda: self.log_message("✓ Configuration uploaded successfully"))
                    self.root.after(0, lambda: messagebox.showinfo("Success", "Configuration uploaded successfully!"))
                else:
                    self.root.after(0, lambda: self.log_message("✗ Upload failed"))
                    self.root.after(0, lambda: messagebox.showerror("Error", "Upload failed!"))
                
                # Clean up temp file
                if os.path.exists(temp_file.name):
                    os.unlink(temp_file.name)
                    
            except Exception as e:
                error_msg = str(e)
                self.root.after(0, lambda: self.log_message(f"✗ Upload error: {error_msg}"))
                self.root.after(0, lambda: messagebox.showerror("Error", f"Upload error: {error_msg}"))
            finally:
                self.root.after(0, self.end_operation)
        
        threading.Thread(target=upload_thread, daemon=True).start()

def main():
    root = tk.Tk()
    app = VersionManagerGUI(root)
    root.mainloop()

if __name__ == "__main__":
    main()