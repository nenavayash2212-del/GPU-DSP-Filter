### \# C++ Parallel DSP Filter



This is a 1D moving average filter written in C++17. It processes about 105MB of raw binary audio data (26.4 million samples).



The main goal of this project is to test C++ standard library parallelism (`std::execution::par\_unseq`) to offload work to an NVIDIA GPU without writing custom CUDA kernels, and to benchmark the CPU vs. GPU data movement bottlenecks.



###### \## Files

\* `src/generator.cpp`: Generates the noisy raw audio data.

\* `src/filter.cpp`: The parallel moving average filter.

\* `scripts/visualize.py`: Plots the before and after waves using matplotlib.



##### \## Requirements

You need the NVIDIA HPC SDK (`nvc++`) to compile this for the GPU. 



#### If you are on Ubuntu/Debian:



```bash

curl -s \[https://developer.download.nvidia.com/hpc-sdk/ubuntu/DEB-GPG-KEY-NVIDIA-HPC-SDK](https://developer.download.nvidia.com/hpc-sdk/ubuntu/DEB-GPG-KEY-NVIDIA-HPC-SDK) | gpg --dearmor -o /usr/share/keyrings/nvidia-hpcsdk-archive-keyring.gpg

echo 'deb \[signed-by=/usr/share/keyrings/nvidia-hpcsdk-archive-keyring.gpg] \[https://developer.download.nvidia.com/hpc-sdk/ubuntu/amd64](https://developer.download.nvidia.com/hpc-sdk/ubuntu/amd64) /' | sudo tee /etc/apt/sources.list.d/nvhpc.list

sudo apt update

sudo apt install -y nvhpc-23-11





#### **Build and Run:**



##### Generate the test dataset:

Bash nvc++ -O3 src/generator.cpp -o generator

./generator



##### Compile and run the filter:

Bash nvc++ -O3 -stdpar=gpu -gpu=cc75 src/filter.cpp -o parallel\_filter

./parallel\_filter





##### Benchmarks Tested on an Intel Xeon CPU and an NVIDIA Tesla T4:



###### \## Benchmarks

Tested on an Intel Xeon CPU and an NVIDIA Tesla T4. 



\*Note: The benchmarks below use a heavy 5,001-point window (132 Billion operations) to make the workload heavily compute-bound and offset the PCIe transfer latency. The visualization graph uses an 11-point window for actual audio preservation.\*



| Target Architecture | Compiler Flag | Execution Time (ms) | Speedup vs Baseline |



| \*\*Tesla T4 GPU\*\* | `-stdpar=gpu -gpu=cc75` | \*\*301.91\*\* | \*\*585.1x\*\* |

| Multi-Core CPU | `-stdpar=multicore` | 6,940.43 | 25.4x |

| Single CPU Core | None (Default) | 176,659.00 | 1.0x (Baseline)|



###### \## Visualizing the Output



To verify the mathematical accuracy of the DSP math, the pipeline outputs the processed data as raw 32-bit float binary files. A Python script (`scripts/visualize.py`) utilizing `matplotlib` is included to render the waveforms.



\*Note: While the hardware benchmarks above utilized a 5,001-point window to maximize compute intensity, the visualization below was generated using an 11-point moving average. This smaller window size is mathematically required to smooth the high-frequency noise without swallowing the underlying 440 Hz low-frequency sine wave.\*



!\[DSP Filter Results](assets/output\_graph.png)











