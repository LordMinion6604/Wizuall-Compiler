import csv
import sys

if len(sys.argv) != 3:
    print("Usage: python csv_to_space_separated.py <input_csv_file> <output_text_file>")
    sys.exit(1)

input_csv = sys.argv[1]
output_txt = sys.argv[2]

try:
    with open(input_csv, "r") as csv_file, open(output_txt, "w") as txt_file:
        csv_reader = csv.reader(csv_file)
        for row in csv_reader:
            # Join each cell with a space and write to the text file
            txt_file.write(" ".join(row) + "\n")
    print(f"Successfully converted '{input_csv}' to '{output_txt}'")
except FileNotFoundError:
    print(f"Error: The file '{input_csv}' does not exist.")
except Exception as e:
    print(f"An error occurred: {e}")
