#pragma once

#include <string>

class Texture {
public:
    Texture();

    bool gen(std::string path);

    unsigned int id;
private:
    int width;
    int height;
    int nrChannels;
};
