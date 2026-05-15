import sys
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

def main():
    if len(sys.argv) != 4:
        print("Usage: analyzis.py <csv_file> <model_name> <simulation_time>")
        sys.exit(1)
    csv_file = sys.argv[1]
    model_name = sys.argv[2]
    sim_time = float(sys.argv[3])

    df = pd.read_csv(csv_file, header=None, names=['time', 'size'])
    if df.empty:
        return

    mean_size = df['size'].mean()
    total_bytes = df['size'].sum()
    bitrate = total_bytes / sim_time
    delays = df['time'].diff()[1:]
    mean_delay = delays.mean()

    print(f"Model: {model_name}")
    print(f"Mean packet size: {mean_size:.6f}")
    print(f"Mean bitrate: {bitrate:.6f}")
    print(f"Mean inter-packet delay: {mean_delay:.6f} s")

    plt.figure(figsize=(12,5))
    plt.subplot(1,2,1)
    plt.hist(delays, bins=30, edgecolor='black')
    plt.xlabel('Inter-packet delay (s)')
    plt.ylabel('Frequency')
    plt.title('Delay histogram')

    plt.subplot(1,2,2)
    plt.hist(df['size'], bins=30, edgecolor='black')
    plt.xlabel('Packet size')
    plt.ylabel('Frequency')
    plt.title('Packet size histogram')

    plt.suptitle(f'Traffic Model: {model_name}')
    plt.savefig(f'traffic_analysis_{model_name}.png', dpi=150)

if __name__ == "__main__":
    main()