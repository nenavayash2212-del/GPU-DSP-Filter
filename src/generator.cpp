%%writefile generator.cpp
#include<iostream>
#include<chrono>
#include<random>
#include<cmath>
#include<vector>
#include<fstream>
using namespace std;

int main() {
    const double sample_rate = 44100.0; //44.1kHz
    const double frequency = 440.0;  // 440Hz
    const double duration_seconds = 60.0; //60 seconds for testing

    const size_t total_samples = static_cast<size_t>(sample_rate * duration_seconds);
    std::cout <<"Memory Allocated For "<< total_samples <<" samples"<< std::endl;

    std::vector<float> audio_data(total_samples);

    std::mt19937 generator(1337);
    std::uniform_real_distribution<float> noise_distribution(-0.4f, 0.4f);

    std::cout <<"Generating Random Noises"<< std::endl;

    for (size_t i = 0; i < total_samples; ++i) {
        double time = i / sample_rate;

        float clean_sine = std::sin(2*M_PI*frequency*time);

        audio_data[i] = clean_sine + noise_distribution(generator);
    }
    auto start_time = std::chrono::high_resolution_clock::now();
    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end_time - start_time;
    std::cout << "Signal generation took: " << duration.count() << " ms" << std::endl;


    std::string filename = "input_noisy_signal.raw";
    std::cout << "Writing raw binary data to " << filename << "..." << std::endl;

    std::ofstream outfile(filename, std::ios::binary);
    if (!outfile) {
        std::cerr << "Error: Could not open file for writing!" << std::endl;
        return 1;
    }


    outfile.write(reinterpret_cast<const char*>(audio_data.data()), audio_data.size() * sizeof(float));
    outfile.close();


    double file_size_mb = (audio_data.size() * sizeof(float)) / (1024.0 * 1024.0);
    std::cout << "Success! Created a " << file_size_mb << " MB file." << std::endl;

    return 0;



}