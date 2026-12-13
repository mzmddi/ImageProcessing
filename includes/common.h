#ifndef COMMON_H
#define COMMON_H
// --- NOTES ---
/*
Commong code shared by more than one file
*/
// --- INCLUDES ---
#include <vector>
#include <functional>
#include <string>
#include <unordered_map>

// --- CODE ---

struct RGB
{
    std::vector<float> val;
};

struct IMG
{
    int rows, cols;
    int padding;
    int pix_dim;
    std::vector<RGB> pix;
};

struct KERNEL
{
    int dim;
    std::vector<float> kernel;
};

struct CONFIG
{
    std::string input_path;
    std::string output_path;
    std::string operation;
    std::unordered_map<std::string, std::string> other;
};

enum class OPERATIONS
{
    None,
    BoxFilter,
    Histogram,
    HistogramEqualization
};

using FilterFn = std::function<IMG(IMG &, const CONFIG &)>;

const std::unordered_map<OPERATIONS, FilterFn> &get_operation_registry();

void convolate(KERNEL &kernel, IMG &img);

#endif