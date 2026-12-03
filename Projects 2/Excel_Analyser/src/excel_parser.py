import pandas as pd
import re
from typing import List, Dict, Tuple
import os
import warnings
from openpyxl import Workbook
from openpyxl.styles import Font, Alignment, PatternFill
import warnings

warnings.filterwarnings('ignore')

class ExcelParser:
    def __init__(self):
        self.data_records = []
    
    def parse_excel_file(self, file_path: str) -> List[Tuple[str, str, float]]:
        records = []
        
        try:
            df = pd.read_excel(file_path, header=None, engine=None)
            company = None
            last_id = None
            

            for idx, row in df.iterrows():
                if idx < 4:
                    continue
                
                if len(row) > 3:
                    cell_d = row.iloc[3]
                    if isinstance(cell_d, str):
                        cell_d_str = str(cell_d)

                        end_markers = ["銷貨合計:", "Total coinage:", "合計:", "總計:", "TOTAL"]
                        if any(marker in cell_d_str for marker in end_markers):
                            break
                        if "銷貨小計:" in cell_d_str or "退貨小計:" in cell_d_str:
                            continue
                
                # Get values from columns A, B, S
                # Column A (0): ID, Column B (1): Company, Column S (18): Price 
                
                cell_a = row.iloc[0] if len(row) > 0 else None
                cell_b = row.iloc[1] if len(row) > 1 else None
                
                price = 0
                price_found = False

                if len(row) > 18:
                    cell_s = row.iloc[18]
                    if pd.notna(cell_s):
                        price, price_found = self.extract_price(cell_s)
                
                if not price_found:
                    for col_idx in range(len(row)):
                        if col_idx != 0 and col_idx != 1:  
                            cell_val = row.iloc[col_idx]
                            if pd.notna(cell_val):
                                temp_price, found = self.extract_price(cell_val)
                                if found:
                                    price = temp_price
                                    price_found = True
                                    break

                if company is None and cell_b is not None and pd.notna(cell_b):
                    company_str = str(cell_b).strip()
                    if company_str and company_str not in ["", "nan", "None"]:
                        company = company_str

                current_id = None
                if cell_a is not None and pd.notna(cell_a):
                    id_str = str(cell_a).strip()
                    if id_str and id_str not in ["", "nan", "None"]:
                        current_id = id_str
                        last_id = current_id
                
                if current_id is None and last_id is not None:
                    current_id = last_id
                
                if not current_id or not company:
                    continue
                
                if price_found:
                    records.append((current_id, company, price))
            
            # print(f"  Parsed {len(records)} records for company: {company}")
            return records
            
        except Exception as e:
            print(f"Error parsing {file_path}: {str(e)}")
            import traceback
            traceback.print_exc()
            return records
    
    def extract_price(self, value):
        price = 0
        found = False
        
        try:
            if pd.isna(value):
                return price, found
            
            if isinstance(value, (int, float)):
                price = float(value)
                found = True
            elif isinstance(value, str):
                clean_str = value.strip()
                clean_str = re.sub(r'[^\d.-]', '', clean_str)
                if clean_str:
                    price = float(clean_str)
                    found = True
            return price, found
        except:
            return price, found
    
    def parse_multiple_files(self, file_paths: List[str]) -> Dict[str, List[Tuple]]:
        
        all_records = {}
        
        for file_path in file_paths:
            print(f"\nParsing: {file_path}")
            records = self.parse_excel_file(file_path)
            
            if records:
                for record in records:
                    company = record[1]
                    if company not in all_records:
                        all_records[company] = []
                    all_records[company].append(record)
        
        # print(f"\nTotal companies found: {len(all_records)}")
        for company, recs in all_records.items():
            print(f"Company -> {company}: {len(recs)} records")
        
        return all_records


class ReportGenerator:
    def __init__(self):
        # ID classification rules
        self.prefix_rules = {
            '8PM' : '8PM (Exclude 8PMC)',
            '8PMC': '8PMC',
            '8PS' : '8PS' ,
            '8PE' : '8PE' ,
            '8PH' : '8PH' ,
            '8HP5': '8HP5',
            '8HP2': '8HP2',
            '8HU' : '8HU' ,
            '8WIA': '8WIA',
            '8WIM': '8WIM',
            '8D0' : '8D0'
        }
        
         # Product descriptions
        self.product_descriptions = {
            '8PM (Exclude 8PMC)': 'M PLC',
            '8PMC': 'Remote IO\n(Coupler)',
            '8PS' : 'FBs',
            '8PE' : 'B1/B1z',
            '8PH' : 'HB1',
            '8HP5': 'P5 HMI',
            '8HP2': 'P2 HMI',
            '8HU' : 'FvRT(IGU)',
            '8WIA': 'iAccess',
            '8WIM': 'iMonitor',
            '8SA_____0\n9SC3_____0': 'SC3 EtherCAT\n(Drive)',
            '8SA_____1\n9SC3_____1': 'SC3 Pulse\n(Drive)',
            '8D0': 'Power Supply'
        }
    
    def matches_prefix_rule(self, id_str: str, prefix: str) -> bool:
        # Check if ID matches a prefix rule
        if not isinstance(id_str, str):
            id_str = str(id_str)
        
        if prefix == '8PM':
            return id_str.startswith('8PM') and not id_str.startswith('8PMC')
        return id_str.startswith(prefix)
    
    def matches_pattern_rule(self, id_str: str, pattern: str) -> bool:
        # Check if ID matches a pattern rule
        if not isinstance(id_str, str):
            id_str = str(id_str)
        
        id_str = id_str.strip()
        
        if pattern == '8SA_____0':
            return (len(id_str) == 9 and 
                    id_str.startswith('8SA') and 
                    id_str.endswith('0'))
        elif pattern == '8SA_____1':
            return (len(id_str) == 9 and 
                    id_str.startswith('8SA') and 
                    id_str.endswith('1'))
        elif pattern == '9SC3_____0':
            return (len(id_str) == 10 and 
                    id_str.startswith('9SC3') and 
                    id_str.endswith('0'))
        elif pattern == '9SC3_____1':
            return (len(id_str) == 10 and 
                    id_str.startswith('9SC3') and 
                    id_str.endswith('1'))
        return False
    
    def calculate_sums_by_company(self, data_by_company: Dict[str, List[Tuple]]) -> Dict[str, Dict[str, float]]:

        results = {}
        
        for company, records in data_by_company.items():
            # print(f"\nProcessing company: {company}")
            company_results = {}
            
            all_rules = list(self.prefix_rules.values()) + ['8SA_____0', '8SA_____1', '9SC3_____0', '9SC3_____1']
            for rule_name in all_rules:
                company_results[rule_name] = 0.0
            
            # sums each record
            for id_str, _, price in records:
                id_str = str(id_str).strip()
                
                # Check prefix rules
                for prefix, rule_name in self.prefix_rules.items():
                    if self.matches_prefix_rule(id_str, prefix):
                        company_results[rule_name] += price
                
                # Check pattern rules
                if self.matches_pattern_rule(id_str, '8SA_____0'):
                    company_results['8SA_____0'] += price
                if self.matches_pattern_rule(id_str, '8SA_____1'):
                    company_results['8SA_____1'] += price
                if self.matches_pattern_rule(id_str, '9SC3_____0'):
                    company_results['9SC3_____0'] += price
                if self.matches_pattern_rule(id_str, '9SC3_____1'):
                    company_results['9SC3_____1'] += price
            
            results[company] = company_results
        
        return results
    
    def generate_excel_report(self, summary_data: Dict[str, Dict[str, float]], 
                            output_dir: str,
                            filename: str = "final_report.xlsx") -> str:

        from openpyxl import Workbook
        from openpyxl.styles import Font, Alignment, PatternFill, Border, Side
        
        wb = Workbook()
        ws = wb.active
        ws.title = "Summary Report"

        thin_border = Border(
            left=Side(style='thin'),
            right=Side(style='thin'),
            top=Side(style='thin'),
            bottom=Side(style='thin')
        )

        ws.merge_cells('A1:N1')
        title_cell = ws.cell(row=1, column=1, value="FATEK Summary Chart")
        title_cell.font = Font(bold=True, size=14)
        title_cell.alignment = Alignment(horizontal='center', vertical='center')
        
        # Main Header
        main_headers = [
            "ID",
            "8PM\n(Exclude 8PMC)",
            "8PMC",
            "8PS" ,
            "8PE" ,
            "8PH" ,
            "8HP5",
            "8HP2",
            "8HU" ,
            "8WIA",
            "8WIM",
            "8SA_____0\n9SC3_____0",
            "8SA_____1\n9SC3_____1",
            "8D0"
        ]
        
        # Write headers
        for col_idx, header in enumerate(main_headers, 1):
            cell = ws.cell(row=2, column=col_idx, value=header)
            cell.font = Font(bold=True)
            cell.alignment = Alignment(horizontal='center', vertical='center', wrap_text=True)
            cell.fill = PatternFill(start_color="E6B8B7", end_color="E6B8B7", fill_type="solid")
            cell.border = thin_border
        
        # Product Description
        desc_headers = [
            "Distributor",
            "M PLC",
            "Remote IO\n(Coupler)",
            "FBs",
            "B1/B1z",
            "HB1",
            "P5 HMI",
            "P2 HMI",
            "FvRT(IGU)",
            "iAccess",
            "iMonitor",
            "SC3 EtherCAT\n(Drive)",
            "SC3 Pulse\n(Drive)",
            "Power Supply"
        ]
        
        for col_idx, header in enumerate(desc_headers, 1):
            cell = ws.cell(row=3, column=col_idx, value=header)
            cell.font = Font(italic=True)
            cell.alignment = Alignment(horizontal='center', vertical='center', wrap_text=True)
            cell.fill = PatternFill(start_color="D9EAD3", end_color="D9EAD3", fill_type="solid")
            cell.border = thin_border
            
        start_row = 4
        
        # number sequentially
        for idx, (company, company_data) in enumerate(summary_data.items(), 1):
            data_row = start_row + idx - 1
            
            # Col1: ID number (sequential)
            ws.cell(row=data_row, column=1, value=company)
            
            # Col2: 8PM (Exclude 8PMC)
            ws.cell(row=data_row, column=2, value=round(company_data.get('8PM (Exclude 8PMC)', 0), 2))
            
            # Col3: 8PMC
            ws.cell(row=data_row, column=3, value=round(company_data.get('8PMC', 0), 2))
            
            # Col4: 8PS
            ws.cell(row=data_row, column=4, value=round(company_data.get('8PS', 0), 2))
            
            # Col5: 8PE
            ws.cell(row=data_row, column=5, value=round(company_data.get('8PE', 0), 2))
            
            # Col6: 8PH
            ws.cell(row=data_row, column=6, value=round(company_data.get('8PH', 0), 2))
            
            # Col7: 8HP5
            ws.cell(row=data_row, column=7, value=round(company_data.get('8HP5', 0), 2))
            
            # Col8: 8HP2
            ws.cell(row=data_row, column=8, value=round(company_data.get('8HP2', 0), 2))
            
            # Col9: 8HU
            ws.cell(row=data_row, column=9, value=round(company_data.get('8HU', 0), 2))
            
            # Col10: 8WIA
            ws.cell(row=data_row, column=10, value=round(company_data.get('8WIA', 0), 2))
            
            # Col11: 8WIM
            ws.cell(row=data_row, column=11, value=round(company_data.get('8WIM', 0), 2))
            
            # Col12: 8SA_____0 + 9SC3_____0
            combined_0 = company_data.get('8SA_____0', 0) + company_data.get('9SC3_____0', 0)
            ws.cell(row=data_row, column=12, value=round(combined_0, 2))
            
            # Col13: 8SA_____1 + 9SC3_____1
            combined_1 = company_data.get('8SA_____1', 0) + company_data.get('9SC3_____1', 0)
            ws.cell(row=data_row, column=13, value=round(combined_1, 2))
            
            # Col14: 8D0
            ws.cell(row=data_row, column=14, value=round(company_data.get('8D0', 0), 2))
            
            for col in range(1, 15):
                ws.cell(row=data_row, column=col).border = thin_border
                ws.cell(row=data_row, column=col).alignment = Alignment(horizontal='center', vertical='center')
                if col > 1:
                    ws.cell(row=data_row, column=col).number_format = '#,##0.00'
        
        column_widths = [12, 12, 12, 20, 20, 10, 12, 12, 12, 12, 12, 15, 15, 12]
        for i, width in enumerate(column_widths, 1):
            ws.column_dimensions[chr(64 + i)].width = width
        
        os.makedirs(output_dir, exist_ok=True)
        
        # Save file
        output_file = os.path.join(output_dir, filename)
        wb.save(output_file)
        
        print(f"\n✓ Report generated successfully!")
        print(f"✓ File: {output_file}")
        return output_file


def main():
    # Initialize
    parser = ExcelParser()
    generator = ReportGenerator()

    input_dir = "." 
    excel_files = [f for f in os.listdir(input_dir) if f.lower().endswith(('.xls', '.xlsx'))]
    
    if not excel_files:
        print("No Excel files found in directory")
        return
    
    print(f"Found {len(excel_files)} Excel files:")
    for file in excel_files:
        print(f"  - {file}")
    
    # Parse all
    file_paths = [os.path.join(input_dir, f) for f in excel_files]
    all_data = parser.parse_multiple_files(file_paths)
    
    if not all_data:
        print("No data extracted from files")
        return
    
    summary_data = generator.calculate_sums_by_company(all_data)
    
    # Generate report
    output_dir = "./output"
    generator.generate_excel_report(summary_data, output_dir)


if __name__ == "__main__":
    main()