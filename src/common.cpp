// --- NOTES ---

// --- INCLUDES ---
#include <functional>
#include <unordered_map>
#include <iostream>

#include "common.h"
#include "functions.h"
#include "core.h"

// --- CODE ---

const std::unordered_map<OPERATIONS, FilterFn> &get_operation_registry()
{
    static const std::unordered_map<OPERATIONS, FilterFn> registry = {
        {OPERATIONS::BoxFilter, apply_box_filter},
        {OPERATIONS::Histogram, apply_histogram}};
    return registry;
}

void convolate(KERNEL &kernel, IMG &img)
{
    const int real_rows = img.rows;
    const int real_cols = img.cols;

    int channels = img.pix_dim;

    int padding = kernel.dim / 2;

    const int padded_rows = real_rows + 2 * padding;
    const int padded_cols = real_cols + 2 * padding;
    // the two is hard coded because there's 2 sides of a 2d image

    size_t total_padded_size = static_cast<size_t>(padded_cols) * static_cast<size_t>(padded_rows);

    std::vector<RGB> padded_pix(total_padded_size);

    for (int i = 0; i < padded_rows; i++)
    {
        bool isOutsideRows = (i < padding || i >= padding + real_rows) ? true : false;

        for (int j = 0; j < padded_cols; j++)
        {
            bool isOutsideCols = (j < padding || j >= padding + real_cols) ? true : false;

            if (isOutsideRows || isOutsideCols)
            {
                // in the padded area, so the RGB struct is 0 * channels

                std::vector<float> v(channels, 0.0f);

                RGB rgb_outside = {
                    .val = v};

                padded_pix[static_cast<size_t>(i) * static_cast<size_t>(padded_cols) + static_cast<size_t>(j)] = rgb_outside;
                continue;
            }
            else
            {
                int src_r = i - padding;
                int src_c = j - padding;
                size_t src_idx = static_cast<size_t>(src_r) * static_cast<size_t>(real_cols) + static_cast<size_t>(src_c);

                padded_pix[static_cast<size_t>(i) * padded_cols + j] = img.pix[src_idx];
            };
        }
    };

    IMG padded_img = {
        .rows = padded_rows,
        .cols = padded_cols,
        .padding = padding,
        .pix_dim = channels,
        .pix = padded_pix};

    const int half_kernel_dim = kernel.dim / 2;

    for (int i = 0; i < real_rows; i++)
    {

        for (int j = 0; j < real_cols; j++)
        {
            size_t center_idx = static_cast<size_t>(i + padding) * static_cast<size_t>(padded_cols) + static_cast<size_t>(j + padding);

            std::vector<float> running_sum(static_cast<size_t>(channels), 0.0f);
            // running sum for the channels

            size_t kernel_counter = 0;

            for (int ki = -half_kernel_dim; ki <= half_kernel_dim; ++ki)
            {
                for (int kj = -half_kernel_dim; kj <= half_kernel_dim; ++kj)
                {

                    const std::ptrdiff_t delta = static_cast<std::ptrdiff_t>(ki) * static_cast<std::ptrdiff_t>(padded_cols) + static_cast<std::ptrdiff_t>(kj);

                    const size_t neighbor_idx = static_cast<size_t>(static_cast<std::ptrdiff_t>(center_idx) + delta);
                    // now we have the idx of the neighbor for position ki,kj of center_idx

                    // convolution = sum_over(ki*kj)(kernel[ki,kj]*pixel(i,j))

                    for (int c = 0; c < channels; c++)
                    {
                        // going over every value of the RGB pixel, could be 1 if grayscale, or 3 if rgb, or 4 if rgba

                        running_sum[c] += kernel.kernel[kernel_counter] * padded_img.pix[neighbor_idx].val[c];
                    }
                    kernel_counter++;
                }
            }

            const size_t out_pix_idx = static_cast<size_t>(i) * static_cast<size_t>(real_cols) + static_cast<size_t>(j);

            img.pix[out_pix_idx].val = std::move(running_sum);
        }
    }
};
