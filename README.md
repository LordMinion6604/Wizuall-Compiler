# WizuAll Compiler Project

## Overview
This project implements a compiler for the **WizuAll** language, which processes matrix-based input and produces Python code for visualization. The compiler uses **Lex** for lexical analysis and **Bison** for syntax analysis, and ultimately generates Python scripts that produce plots and visualizations using `matplotlib`.

### Pipeline
- **Input**: A matrix in text format (CSV or PDF).
- **Lexer**: Tokenizes the WizuAll program.
- **Compiler**: Parses and translates the program into C++ code.
- **Code Generation**: Produces Python code for visualization.
- **Output**: Python executes to generate graphs (PNG images).

## Program Structure
- **Lex Lexer**: Recognizes keywords ( `LOAD`, `PLOT`, etc.) and tokens (identifiers, numbers, filenames).
- **Bison Grammar**: Defines program syntax, including conditionals, loops, expressions, assignments, and visualization statements.
- **Symbol Table**: Stores variables and values, allowing scope management.
- **Semantics**:
  - `LOAD "filename.csv"`: Loads matrix data.
  - `var = expression`: Variable assignment.
  - Visualization primitives:
    - `PLOT HEATMAP` – Heatmap of matrix.
    - `PLOT SCATTERPLOT` – Scatter plot.
    - `BAR AVGALL MINALL MAXALL MEDIANALL` – Bar graph of statistics.
    - `BAR FREQUENCY` – Histogram.
    - `CLUSTER` – KMeans clustering visualization.
    - `SLICEROW[int]` – Extracts and plots a row.
    - `SLICECOL[int]` – Extracts and plots a column.

## Code Generation
The compiler generates Python code that:
- Uses `numpy` for matrix operations.
- Uses `matplotlib` for plots.
- Saves the visualizations as `.png` files in the output directory.

# Requirements
- Python 3.8 or later  
- `numpy`  
- `matplotlib`  

# Running
1. Compile the WizuAll compiler:
   ```bash
   make
   ```

- To test the wizuall program, testcases are provided in the testcases directory.
    - you can give the text file as input to the program.
    - e.g. "wizuall < testcases/visual/scatterplot.txt"

- After the input is given the code is generated in output plot.py.

- you can see the visuals by going into the output directory and run.
    - e.g. "python3 plot.py"
    - This generates a png file in the output directory.
