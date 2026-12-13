

// --- NOTES ---

// --- INCLUDES ---
#include <iostream>

#include "functions.h"
#include "common.h"

// --- CODE ---

OPERATIONS parse_operation(const std::string &name)
{
    if (name == "boxfilter")
        return OPERATIONS::BoxFilter;
    if (name == "histogram")
        return OPERATIONS::Histogram;
    return OPERATIONS::None;
}

IMG apply_box_filter(IMG &src, const CONFIG &config)
{
    /*
    Box filter
    Expected in config:
        --kernel N

    Does a box filter convolution over the image
    */

    IMG img = src;

    auto it = config.other.find("--kernel");
    if (it == config.other.end())
    {
        std::cout << "--kernel N was not provided for the boxilter operation. Exiting now." << std::endl;
        std::exit(1);
    }
    else
    {
        int kernel_n;
        try
        {
            kernel_n = std::stoi(it->second);
        }
        catch (const std::exception &)
        {
            std::cout << "--kernel N => N was not a valid integer. Exiting now. " << std::endl;
            std::exit(1);
        }

        const int count = kernel_n * kernel_n;
        const float weight = 1.0f / static_cast<float>(count);

        std::vector<float> ker(count);

        for (int i = 0; i < count; i++)
        {
            ker[i] = weight;
        }

        KERNEL kernel =
            {.dim = kernel_n,
             .kernel = ker};

        convolate(kernel, img);
    }
    return img;
}

IMG apply_histogram(IMG &src, const CONFIG &config)
{
    return src;
}
