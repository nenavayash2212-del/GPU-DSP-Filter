import numpy as np
import matplotlib.pyplot as plt

# 1. Define DSP Parameters (Must match our C++ code)
sample_rate = 44100.0
samples_to_plot = 1000  # Zoom in on the first 1000 samples to see the wave structure

print("Reading raw binary files from C++...")

# 2. Read the raw memory dumps natively as 32-bit floats
noisy_signal = np.fromfile('input_noisy_signal.raw', dtype=np.float32)
clean_signal = np.fromfile('output_clean_signal.raw', dtype=np.float32)

# Create a proper time axis in seconds for the graph X-axis
time_axis = np.arange(samples_to_plot) / sample_rate

# 3. Build the Graphical Plot
plt.figure(figsize=(14, 6))

# Plot the noisy signal first (in the background, slightly transparent)
plt.plot(time_axis, noisy_signal[:samples_to_plot],
         color='red', alpha=0.5, label='Noisy Input (Raw CPU Generator)')

# Plot the clean signal on top (thick line to see the GPU math)
plt.plot(time_axis, clean_signal[:samples_to_plot],
         color='blue', linewidth=2.5, label='Clean Output (GPU 101-pt Filter)')

# Formatting to make it look professional
plt.title('C++ Standard Parallelism: Hardware DSP Filter Results', fontsize=16, fontweight='bold')
plt.xlabel('Time (Seconds)', fontsize=12)
plt.ylabel('Signal Amplitude', fontsize=12)
plt.legend(loc='upper right', fontsize=12)
plt.grid(True, linestyle='--', alpha=0.7)
plt.tight_layout()

# Render the graph to the screen
plt.show()