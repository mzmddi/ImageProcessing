// --- NOTES ---

// --- INCLUDES ---
#include <string>
#include <iostream>
#include <algorithm>
#include <vector>

#include "common.h"
#include "core.h"

#define STB_IMAGE_IMPLEMENTATION
#include "../external/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../external/stb_image_write.h"

// --- CODE ---

void Core::load(std::string filename)
{
    std::cout << "--- App:load() ---" << std::endl;

    int width = 0, height = 0, channels = 0;

    unsigned char *pixels = stbi_load(filename.c_str(), &width, &height, &channels, 0);
    if (!pixels)
    {
        std::cout << "stb_image could not load the image " << filename << " because => \n"
                  << stbi_failure_reason() << std::endl;
        return;
    }

    IMG img;

    img.rows = height;
    img.cols = width;
    img.pix_dim = channels;

    size_t total = static_cast<size_t>(height) * static_cast<size_t>(width) * static_cast<size_t>(channels);

    img.pix.reserve(total);

    for (int i = 0; i < total; i++)
    {
        img.pix.push_back(static_cast<int>(pixels[i]));
    };

    this->input_img = img;

    stbi_image_free(pixels);
};

void Core::save(std::string filename)
{
    std::cout << "--- App:save() ---" << std::endl;
    const IMG &img = this->input_img;

    if (img.rows <= 0 || img.cols <= 0 || img.pix_dim <= 0)
    {
        std::cout << "Cannot save empty or invalid image dimensions: " << img.rows << ", " << img.cols << ", " << img.pix_dim << std::endl;
        return;
    }

    const size_t expected_size = static_cast<size_t>(img.rows) * static_cast<size_t>(img.cols) * static_cast<size_t>(img.pix_dim);

    if (img.pix.size() != expected_size)
    {
        std::cout << "Pixel buffer size mismatch: expected " << expected_size << ", got " << img.pix.size() << std::endl;
        return;
    }

    std::vector<unsigned char> out_bytes(expected_size);

    for (size_t i = 0; i < expected_size; ++i)
    {
        int clamped = std::clamp(img.pix[i], 0, 255);
        out_bytes[i] = static_cast<unsigned char>(clamped);
    }

    const int stride = img.cols * img.pix_dim;

    int ok = stbi_write_png(
        filename.c_str(),
        img.cols,
        img.rows,
        img.pix_dim,
        out_bytes.data(),
        stride);

    if (!ok)
    {
        std::cout << "stb_image_write could not write PNG to '" << filename << std::endl;
    }
};

void Core::parse(int argc, char *argv[])
{

    CONFIG config;

    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];

        if (arg == "--input" && i + 1 < argc)
        {
            config.input_path = argv[++i];
        }

        else if (arg == "--output" && i + 1 < argc)
        {
            config.output_path = argv[++i];
        }

        else if (arg == "--kernel" && i + 1 < argc)
        {
            config.output_path = std::stoi(argv[++i]);
        }

        else
        {
            std::cout << "Unrecognized CLI: " << arg << std::endl;
        };
    };

    this->config = config;
};

void Core::get_IMG_data()
{
    std::cout << "input img shape (rows, cols, dim): \t" << this->input_img.rows << ", " << this->input_img.cols << ", " << this->input_img.pix_dim << std::endl;
    std::cout << "Expected size of image: \t\t" << this->input_img.rows * this->input_img.cols * this->input_img.pix_dim << std::endl;
    std::cout << "Actual size of image: \t\t\t" << this->input_img.pix.size() << std::endl;

    std::cout << "config.input_path: " << this->config.input_path << std::endl;
};

void Core::run()
{
    this->load(this->config.input_path);

    // operation step
    // maybe do a switch case with the function as the value for the enum config.operation?

    this->save(config.output_path);
}