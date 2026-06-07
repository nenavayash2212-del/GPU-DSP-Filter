%%writefile filter.cpp
#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <numeric>
#include <algorithm>
#include <execution>

int main() {
    // 1. Read the raw binary dataset from disk
    std::string filename = "input_noisy_signal.raw";
    std::ifstream infile(filename, std::ios::binary | std::ios::ate);
    if (!infile) {
        std::cerr << "Error: Could not open " << filename << ". Did you run the generator?" << std::endl;
        return 1;
    }

    // Calculate how many floats are in the file based on the byte size
    std::streamsize size = infile.tellg();
    infile.seekg(0, std::ios::beg);
    size_t num_elements = size / sizeof(float);

    // Allocate Unified Memory and dump the file straight into RAM
    std::vector<float> input_signal(num_elements);
    infile.read(reinterpret_cast<char*>(input_signal.data()), size);
    infile.close();

    std::cout << "Loaded " << num_elements << " corrupted samples from disk." << std::endl;

    // 2. Setup DSP Filter Parameters
    // A moving average window of 101 samples (50 looking left, 50 looking right)
    const int window_size = 101;
    const int K = window_size / 2;

    std::vector<float> output_parallel(num_elements);

    // 3. Create the Index Vector trick for std::transform
    std::vector<size_t> indices(num_elements);
    std::iota(indices.begin(), indices.end(), 0);

    std::cout << "Starting GPU-Accelerated Parallel Filter (stdpar)..." << std::endl;
    auto start_par = std::chrono::high_resolution_clock::now();

    // 4. The Hardware Execution (Offloaded to NVIDIA T4 GPU)
    // We capture the raw pointer to the data to guarantee perfectly safe CUDA thread access
    std::transform(std::execution::par_unseq, indices.begin(), indices.end(), output_parallel.begin(),
        [=, raw_ptr = input_signal.data()](size_t i) {

            // Boundary checking to prevent Segmentation Faults at the edges
            int start_idx = std::max(0, static_cast<int>(i) - K);
            int end_idx = std::min(static_cast<int>(num_elements) - 1, static_cast<int>(i) + K);

            float sum = 0.0f;
            int count = end_idx - start_idx + 1;

            // Local thread sliding window calculation
            for (int j = start_idx; j <= end_idx; ++j) {
                sum += raw_ptr[j];
            }

            return sum / count;
        }
    );

    auto end_par = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> par_duration = end_par - start_par;

    std::cout << "========================================" << std::endl;
    std::cout << "🚀 HARDWARE BENCHMARK COMPLETE" << std::endl;
    std::cout << "GPU Execution Time: " << par_duration.count() << " ms" << std::endl;
    std::cout << "========================================" << std::endl;

    // 5. Binary Memory Dump the clean signal back to disk
    std::ofstream outfile("output_clean_signal.raw", std::ios::binary);
    outfile.write(reinterpret_cast<const char*>(output_parallel.data()), output_parallel.size() * sizeof(float));
    outfile.close();

    std::cout << "Clean signal saved to disk successfully." << std::endl;

    return 0;
}