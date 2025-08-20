import numpy as np
import matplotlib.pyplot as plt
with open("../preprocessor/output.txt", "r") as file: data = file.read().split()  # Read the entire file and split by spaces
data = [float(x) for x in data]  # Convert the string data to floats
# --- prepare x and y ---
x = np.arange(len(data))     # 0, 1, 2, … up to data length–1
y = np.array(data)
# --- plot ---
plt.scatter(x, y, s=20, alpha=0.7)  # s=marker size, alpha=transparency
plt.xlabel('Index')
plt.ylabel('Value')
plt.title('Scatter Plot of Loaded Data')
plt.grid(True, linestyle='--', alpha=0.5)
# --- show or save ---
plt.savefig('../output/scatter.png', dpi=300, bbox_inches='tight')
