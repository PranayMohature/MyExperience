#!/usr/bin/env python3

import sys
import os

current_dir = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, current_dir)

try:
    from gui import ExcelAnalyzerGUI
    import tkinter as tk
    
    print("Starting Excel Analyzer...")
    root = tk.Tk()
    app = ExcelAnalyzerGUI(root)
    root.mainloop()
    
except ImportError as e:
    print(f"Error: {e}")
    print("\nPlease install required packages:")
    print("pip install -r requirements.txt")
    
except Exception as e:
    print(f"Unexpected error: {e}")
    import traceback
    traceback.print_exc()
    input("\nPress Enter to exit...")