// --- NOTES ---

// --- INCLUDES ---
#include <string>
#include <iostream>
#include <algorithm>
#include <vector>

#include "common.h"
#include "core.h"
#include "functions.h"

#define STB_IMAGE_IMPLEMENTATION
#include "../external/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../external/stb_image_write.h"

// --- CODE ---

void Core::load(std::string filename)
{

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

    size_t total = static_cast<size_t>(height) * static_cast<size_t>(width);

    img.pix.reserve(total);

    for (int i = 0; i < total; i++)
    {
        std::vector<float> v(channels);

        for (int j = 0; j < channels; j++)
        {
            v[j] = static_cast<float>(pixels[(channels * i) + j]);
        };

        RGB rgb = {
            .val = v};

        img.pix.push_back(rgb);
    };

    this->input_img = img;

    stbi_image_free(pixels);
};

void Core::save(std::string filename)
{
    const IMG &img = this->output_img;

    if (img.rows <= 0 || img.cols <= 0 || img.pix_dim <= 0)
    {
        std::cout << "Cannot save empty or invalid image dimensions: "
                  << img.rows << ", " << img.cols << ", " << img.pix_dim << std::endl;
        return;
    }

    const size_t num_pixels =
        static_cast<size_t>(img.rows) * static_cast<size_t>(img.cols);
    const size_t channels = static_cast<size_t>(img.pix_dim);

    if (img.pix.size() != num_pixels)
    {
        std::cout << "Pixel buffer size mismatch: expected " << num_pixels
                  << ", got " << img.pix.size() << std::endl;
        return;
    }

    std::vector<unsigned char> out_bytes(num_pixels * channels);

    for (size_t i = 0; i < num_pixels; ++i)
    {
        if (img.pix[i].val.size() < channels)
        {
            std::cout << "Pixel channel count mismatch at pixel " << i << std::endl;
            return;
        }

        for (size_t c = 0; c < channels; ++c)
        {
            const float rounded = static_cast<float>(std::lround(img.pix[i].val[c]));
            const float clamped = std::clamp(rounded, 0.0f, 255.0f);
            out_bytes[i * channels + c] = static_cast<unsigned char>(clamped);
        }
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
        std::cout << "stb_image_write could not write PNG to '" << filename << "'" << std::endl;
    }
}

void Core::parse(int argc, char *argv[])
{

    if (argc <= 2)
    {
        std::cout << "No input file path provided. Exiting now." << std::endl;
        std::exit(1);
    }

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

        else if (arg == "--operation" && i + 1 < argc)
        {
            config.operation = argv[++i];
        }

        else if (arg == "--debug")
        {
            config.other[arg] = "yes";
        }

        else if (i + 1 < argc)
        {
            config.other[arg] = argv[++i];
        }
        else
        {
            std::cout << "Unrecognized CLI: " << arg << std::endl;
        }
    };

    this->config = config;

    if (config.input_path.empty() || config.operation.empty() || config.output_path.empty())
    {
        std::cout << "[Input image path / operation / output file path] was not defined. Exiting now." << std::endl;
        std::exit(1);
    }

    config_set = true;
};

void Core::get_debugg_data()
{

    if (!config_set)
    {
        std::cout << "Config was not able to be set. Exiting now." << std::endl;
        std::exit(1);
    };

    std::cout << "input img shape (rows, cols, dim): \t" << this->input_img.rows << ", " << this->input_img.cols << ", " << this->input_img.pix_dim << std::endl;
    std::cout << "Expected size of image: \t\t" << this->input_img.rows * this->input_img.cols * this->input_img.pix_dim << std::endl;
    std::cout << "Actual size of image: \t\t\t" << this->input_img.pix.size() << std::endl;

    std::cout << "config.input_path: \t\t\t" << this->config.input_path << std::endl;
    std::cout << "config.output_path: \t\t\t" << this->config.output_path << std::endl;
    std::cout << "config.operation: \t\t\t" << this->config.operation << std::endl;

    for (const auto &[key, value] : this->config.other)
    {
        std::cout << "config.other\t\t\t\t[" << key << "]: " << value << std::endl;
    };
};

void Core::run(int argc, char *argv[])
{

    this->parse(argc, argv);

    this->load(this->config.input_path);

    if (!config_set)
    {
        std::cout << "Config was not able to be set. Exiting now." << std::endl;
        std::exit(1);
    };

    auto check_debug = config.other.find("--debug");
    if (check_debug != config.other.end())
    {
        std::cout << "--- DEBUG ---" << std::endl;
        this->get_debugg_data();
    };

    OPERATIONS op = parse_operation(this->config.operation);
    const auto &registry = get_operation_registry();

    auto it = registry.find(op);
    if (it != registry.end())
    {
        this->output_img = it->second(this->input_img, this->config);
    }
    else
    {
        std::cout << "No matching operation for '" << this->config.operation << "', saving original image." << std::endl;
        this->output_img = this->input_img;
    }

    bool sameRows = (this->input_img.rows == this->output_img.rows) ? true : false;
    bool sameCols = (this->input_img.cols == this->output_img.cols) ? true : false;
    bool sameChannels = (this->input_img.pix_dim == this->output_img.pix_dim) ? true : false;

    if (!sameRows)
    {
        std::cout << "Row mismatch: input=" << this->input_img.rows << ", output=" << this->output_img.rows << std::endl;
    }
    else if (!sameCols)
    {
        std::cout << "Col mismatch: input=" << this->input_img.cols << ", output=" << this->output_img.cols << std::endl;
    }
    else if (!sameChannels)
    {
        std::cout << "Channel mismatch: input=" << this->input_img.pix_dim << ", output=" << this->output_img.pix_dim << std::endl;
    }

    this->save(config.output_path);
};