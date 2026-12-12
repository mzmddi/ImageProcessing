#ifndef COMMON_H
#define COMMON_H
// --- NOTES ---
/*
Commong code shared by more than one file
*/
// --- INCLUDES ---
#include <vector>

// --- CODE ---

struct IMG
{
    int rows, cols;
    int padding;
    int pix_dim;
    std::vector<int> pix;
};

#endif