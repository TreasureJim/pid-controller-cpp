#!/usr/bin/env python3
import sys
import matplotlib.pyplot as plt

def main():
    # Check if filename was provided
    if len(sys.argv) < 2:
        print("Usage: python plot_data.py <filename>")
        sys.exit(1)
    
    filename = sys.argv[1]
    
    try:
        # Read the file
        with open(filename, 'r') as file:
            content = file.read().strip()
        
        # Parse the comma-separated values
        # Remove trailing comma if present and split
        if content.endswith(','):
            content = content[:-1]
        
        values = [float(x) for x in content.split(',')]
        
        # Create the plot
        plt.figure(figsize=(12, 6))
        plt.plot(values, 'b-', linewidth=1.5, marker='o', markersize=2)
        plt.title(f'Data from {filename}')
        plt.xlabel('Index')
        plt.ylabel('Value')
        plt.grid(True, alpha=0.3)
        plt.tight_layout()
        
        # Show the plot
        plt.show()
        
        print(f"Successfully plotted {len(values)} data points")
        print(f"Range: {min(values):.3f} to {max(values):.3f}")
        
    except FileNotFoundError:
        print(f"Error: File '{filename}' not found")
        sys.exit(1)
    except ValueError as e:
        print(f"Error parsing file: {e}")
        print("Make sure the file contains comma-separated numeric values")
        sys.exit(1)
    except Exception as e:
        print(f"An error occurred: {e}")
        sys.exit(1)

if __name__ == "__main__":
    main()
