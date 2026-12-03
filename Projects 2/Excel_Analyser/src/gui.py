import tkinter as tk
from tkinter import ttk, filedialog, messagebox
import os
import threading
import json
from excel_parser import ExcelParser, ReportGenerator

class ExcelAnalyzerGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("Excel Analyzer")  
        self.root.geometry("700x550")
        
        self.excel_files = []
        self.output_path = tk.StringVar() 
        
        self.current_thread = None
        self.config_file = "excel_analyzer_config.json"

        self.load_config()
        
        self.setup_ui()
    
    def load_config(self):

        try:
            if os.path.exists(self.config_file):
                with open(self.config_file, 'r') as f:
                    config = json.load(f)
                    if 'output_dir' in config:
                        self.output_path.set(config['output_dir'] + "/")
                    elif 'output_path' in config:  
                        full_path = config['output_path']
                        if full_path:
                            dir_path = os.path.dirname(full_path)
                            self.output_path.set(dir_path + "/")
        except Exception as e:
            print(f"Error loading config: {e}")
            self.output_path.set("")
    
    def save_config(self):
        try:
            full_path = self.output_path.get().strip()
            if full_path:
                if full_path.endswith('.xlsx') or '.' in os.path.basename(full_path):
                    output_dir = os.path.dirname(full_path)
                else:
                    output_dir = full_path
                
                config = {
                    'output_dir': output_dir
                }
                with open(self.config_file, 'w') as f:
                    json.dump(config, f)
        except:
            pass
    
    def setup_ui(self):
        style = ttk.Style()
        style.configure('Title.TLabel', font=('Arial', 16, 'bold'))
        style.configure('Subtitle.TLabel', font=('Arial', 12))
        
        # Title
        ttk.Label(self.root, text="Excel Analyzer", style='Title.TLabel').pack(pady=10)
        
        # Section 1
        frame1 = ttk.LabelFrame(self.root, text="1. Select Excel Files", padding=10)
        frame1.pack(fill='x', padx=20, pady=10)
        
        browse_frame = ttk.Frame(frame1)
        browse_frame.pack(side='left', fill='x', expand=True)
        
        ttk.Button(browse_frame, text="Browse Excel Files", 
                  command=self.browse_excel_files).pack(side='left', padx=5)
        
        self.info_btn = ttk.Button(
            browse_frame, 
            text="ℹ", 
            command=self.show_data_fields,
            width=3,
            state='disabled'
        )
        self.info_btn.pack(side='left', padx=5)
        
        self.file_count_label = ttk.Label(frame1, text="No files selected")
        self.file_count_label.pack(side='left', padx=20)
        
        # Section 2
        frame2 = ttk.LabelFrame(self.root, text="2. Output File", padding=10)
        frame2.pack(fill='x', padx=20, pady=10)
        
        ttk.Label(frame2, text="Output File:").pack(side='left', padx=5)                    
        ttk.Entry(frame2, textvariable=self.output_path, width=60).pack(side='left', padx=5)
        ttk.Button(frame2, text="Browse", 
                  command=self.browse_output).pack(side='left', padx=5)
        
        
        # Section 3
        frame3 = ttk.Frame(self.root)
        frame3.pack(pady=20)
        button_frame = ttk.Frame(frame3)
        button_frame.pack()
        self.generate_btn = ttk.Button(
            button_frame, 
            text="Generate Report", 
            command=self.generate_report,
            width=15
        )
        self.generate_btn.pack(side='left', padx=5)
        
        self.clear_btn = ttk.Button(
            button_frame, 
            text="Clear All", 
            command=self.clear_all,
            width=15
        )
        self.clear_btn.pack(side='left', padx=5)
         
        # Log Area
        frame4 = ttk.LabelFrame(self.root, text="Status", padding=10)
        frame4.pack(fill='both', expand=True, padx=20, pady=10)
        
        # text widget
        scrollbar = ttk.Scrollbar(frame4)
        scrollbar.pack(side='right', fill='y')
        
        self.status_text = tk.Text(frame4, height=10, width=80, yscrollcommand=scrollbar.set)
        self.status_text.pack(side='left', fill='both', expand=True)
        scrollbar.config(command=self.status_text.yview)
        
        self.status_text.config(state='disabled')
        
        # Progress bar
        self.progress = ttk.Progressbar(self.root, mode='indeterminate')
        self.progress.pack(fill='x', padx=20, pady=(0, 10))
        
    def browse_excel_files(self):
        files = filedialog.askopenfilenames(
            title="Select Excel Files",
            filetypes=[("Excel files", "*.xlsx *.xls"), ("All files", "*.*")]
        )
        if files:
            self.excel_files = list(files)
            self.file_count_label.config(text=f"{len(files)} file(s) selected")
            self.info_btn.config(state='normal')
            
            self.log_status("=" * 50)
            self.log_status("SELECTED FILES:")
            for i, file_path in enumerate(self.excel_files, 1):
                file_name = os.path.basename(file_path)
                self.log_status(f"  {i}. {file_name}")
            self.log_status("=" * 50)
            self.log_status("Click the ℹ button to see data fields being captured.")
    
    def browse_output(self):
        current_path = self.output_path.get().strip()
        initial_dir = ""
        initial_file = ""
        
        if current_path:
            
            if os.path.isdir(current_path):
                initial_dir = current_path
            elif '.' in os.path.basename(current_path):
                initial_dir = os.path.dirname(current_path)
                initial_file = os.path.basename(current_path)
            else:
                initial_dir = current_path
        
        filename = filedialog.asksaveasfilename(
            title="Save Report As",
            defaultextension=".xlsx",
            filetypes=[("Excel files", "*.xlsx"), ("All files", "*.*")],
            initialdir=initial_dir if initial_dir else None,
            initialfile=initial_file if initial_file else ""
        )
        
        if filename:
            self.output_path.set(filename)
            self.save_config()
    
    def show_data_fields(self):
        info_text = """
        DATA FIELDS BEING CAPTURED:
        ===========================
        
        From Excel Files:
        • Item Number    → Column A (A5, A6, A7...)
        • Customer Name  → Column B (B5, B6, B7...)
        • Sales Amount   → Column S (S5, S6, S7...) or auto-detected
        
        Rules Applied:
        • 8PM (Exclude 8PMC)  → IDs starting with 8PM (but not 8PMC)
        • 8PMC                → IDs starting with 8PMC
        • 8PS                 → IDs starting with 8PS
        • 8PE                 → IDs starting with 8PE
        • 8PH                 → IDs starting with 8PH
        • 8HP5                → IDs starting with 8HP5
        • 8HP2                → IDs starting with 8HP2
        • 8HU                 → IDs starting with 8HU
        • 8WIA                → IDs starting with 8WIA
        • 8WIM                → IDs starting with 8WIM
        • 8SA_____0           → 9 chars, starts with 8SA, ends with 0
        • 8SA_____1           → 9 chars, starts with 8SA, ends with 1
        • 9SC3_____0          → 10 chars, starts with 9SC3, ends with 0
        • 9SC3_____1          → 10 chars, starts with 9SC3, ends with 1
        • 8D0                 → IDs starting with 8D0
        """
        
        info_window = tk.Toplevel(self.root)
        info_window.title("Data Fields Info")
        info_window.geometry("600x400")
        
        text_widget = tk.Text(info_window, wrap='word', padx=10, pady=10)
        text_widget.insert('1.0', info_text)
        text_widget.config(state='disabled')
        text_widget.pack(fill='both', expand=True, padx=10, pady=10)
        
        ttk.Button(info_window, text="Close", 
                  command=info_window.destroy).pack(pady=10)
    
    def log_status(self, message):
        self.status_text.config(state='normal')
        self.status_text.insert('end', f"{message}\n")
        self.status_text.see('end')
        self.status_text.config(state='disabled')
        self.root.update()
    
    def generate_report(self):
        if not self.excel_files:
            messagebox.showerror("Error", "Please select at least one Excel file")
            return
        
        output_text = self.output_path.get().strip()
        if not output_text:
            messagebox.showerror("Error", "Please enter an output file path")
            return
        
        output_path = self.output_path.get().strip()
        if not output_path.lower().endswith('.xlsx'):
            output_path += '.xlsx'
            self.output_path.set(output_path)
        
        output_dir = os.path.dirname(output_path)
        output_filename = os.path.basename(output_path)
        
        if output_dir and not os.path.exists(output_dir):
            try:
                os.makedirs(output_dir, exist_ok=True)
                self.log_status(f"Created directory: {output_dir}")
            except Exception as e:
                messagebox.showerror("Error", f"Cannot create directory:\n{str(e)}")
                return
        
        # Disable buttons
        self.generate_btn.config(state='disabled')
        self.clear_btn.config(state='disabled')
        self.info_btn.config(state='disabled')
        self.save_config()
        
        self.progress.start()
        self.log_status("Starting report generation...")
        self.log_status(f"Output file: {output_filename}")
        self.log_status(f"Output directory: {output_dir}")
        

        self.current_thread = threading.Thread(
            target=self.process_files,
            args=(output_dir, output_filename)
        )
        self.current_thread.daemon = True
        self.current_thread.start()
        
    def process_files(self, output_dir, output_filename):
        try:
            # Parse Excel files
            self.log_status("Parsing Excel files...")
            parser = ExcelParser()
            data_by_company = parser.parse_multiple_files(self.excel_files)
            
            if not data_by_company:
                self.root.after(0, lambda: messagebox.showerror("Error", "No valid data found in the selected files"))
                self.root.after(0, self.handle_no_valid_data)
                return
            
            self.log_status(f"Found data for {len(data_by_company)} company(s)")
            
            # Calculate sums
            self.log_status("Calculating price sums by ID rules...")
            report_gen = ReportGenerator()
            summary_data = report_gen.calculate_sums_by_company(data_by_company)
            
            # Generate final report
            self.log_status("Generating final Excel report...")
            
            output_file = report_gen.generate_excel_report(
                summary_data, 
                output_dir,
                output_filename
            )
            
            # Update GUI
            self.root.after(0, lambda: self.on_generation_complete(output_file))
            
        except Exception as e:
            self.root.after(0, lambda: self.on_generation_error(str(e)))
    
    def handle_no_valid_data(self):
        self.reset_ui_state()
        self.log_status("Error: No valid data found in selected files")
 
    def on_generation_complete(self, output_file):
        self.reset_ui_state()
        self.log_status(f"✓ Report saved to: {output_file}")
        self.log_status("✓ Process completed successfully!")
        
        messagebox.showinfo("Success", 
                          f"Report generated successfully!\n\n"
                          f"File: {os.path.basename(output_file)}\n"
                          f"Location: {os.path.dirname(output_file)}")
    
    def on_generation_error(self, error_msg):
        self.reset_ui_state()
        self.log_status(f"✗ Error: {error_msg}")
        messagebox.showerror("Error", f"An error occurred:\n{error_msg}")
    
    def reset_ui_state(self):
        self.progress.stop()
        self.generate_btn.config(state='normal')
        self.clear_btn.config(state='normal') 
        if self.excel_files:
            self.info_btn.config(state='normal') 
        
    def clear_all(self):
        # Clear file selection
        self.excel_files = []
        self.file_count_label.config(text="No files selected")
        self.info_btn.config(state='disabled')
        
        # Clear status log
        self.status_text.config(state='normal')
        self.status_text.delete('1.0', tk.END)
        self.status_text.config(state='disabled')
        
        # Reset UI state
        self.reset_ui_state()
        self.save_config()
        
        # Log the clear action
        self.status_text.config(state='normal')
        self.status_text.insert('end', "All fields cleared. Ready for new analysis.\n")
        self.status_text.config(state='disabled')

def main():
    root = tk.Tk()
    app = ExcelAnalyzerGUI(root)
    root.mainloop()


if __name__ == "__main__":
    main()