#ifndef CORE_H
#define CORE_H

// --- NOTES ---

// --- INCLUDES ---
#include <string>

#include "common.h"
#include "functions.h"

// --- CODE ---

class Core
{

    IMG input_img;
    IMG output_img;
    CONFIG config;

    bool config_set = false;

public:
    Core() {};
    void run(int argc, char *argv[]);

private:
    void parse(int argc, char *argv[]);
    void load(std::string filename);
    void save(std::string filename);
    void parse_op(std::string operation);

public:
    // --- TESTING AREA ---
    void get_debugg_data();
};

#endif