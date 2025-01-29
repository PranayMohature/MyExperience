import html

def parse_line(line):
    """Parse a line from the lint report to extract relevant information."""
    parts = line.split()
    file_line = parts[0].split(':')
    file_name = file_line[0]
    line_number = file_line[1] if len(file_line) > 1 else ""
    misra_rule = " ".join(parts[3:5]).strip('[]')
    message = " ".join(parts[5:])
    return file_name, line_number, misra_rule, message

# Initialize HTML document
html_report = """
<html>
<head>
<title>MISRA Analysis Report</title>
<style>
body { font-family: Arial, sans-serif; }
table { border-collapse: collapse; width: 100%; }
th, td { border: 1px solid black; padding: 8px; text-align: left; }
th { background-color: #f2f2f2; }
.note { color: #007bff; }
.warning { color: #e65100; }
.error { color: #b71c1c; }
</style>
</head>
<body>
<h1>MISRA Analysis Report</h1>
<table>
<tr><th>File</th><th>Line</th><th>MISRA Rule</th><th>Message</th></tr>
"""

with open('lint_report.txt', 'r') as report_file:
    for line in report_file:
        if "note" in line or "warning" in line or "error" in line:  # Filter lines
            file_name, line_number, misra_rule, message = parse_line(line)
            # Escape HTML characters in message
            message = html.escape(message)
            # Determine row class based on the type of message
            row_class = "note" if "note" in line else "warning" if "warning" in line else "error"
            # Add a row to the HTML table
            html_report += f"<tr class='{row_class}'><td>{html.escape(file_name)}</td><td>{line_number}</td><td>{misra_rule}</td><td>{message}</td></tr>\n"

# Close the HTML document
html_report += """
</table>
</body>
</html>
"""

# Write the HTML report to a file
with open('lint_report.html', 'w') as html_file:
    html_file.write(html_report)

