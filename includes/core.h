#ifndef CORE_H
#define CORE_H

// --- NOTES ---

// --- INCLUDES ---
#include <string>

#include "common.h"

// --- CODE ---

class Core
{

    IMG input_img;

public:
    Core() {};

    void load(std::string filename);
    void save(std::string filename);


    // --- TESTING AREA ---

    void get_IMG_data();
};

#endif