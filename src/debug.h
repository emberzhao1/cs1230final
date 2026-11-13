#pragma once
#include <GL/glew.h>
#include <iostream>

namespace Debug
{
// Add file name and line number parameters
inline void glErrorCheck(const char* filename, int lineNumber) {
    GLenum errorNumber = glGetError();
    while (errorNumber != GL_NO_ERROR) {
        std::cout << errorNumber << "Error in file: " << filename << " at line number " << lineNumber << std::endl;
        errorNumber = glGetError();
    }
}
}

// Add a preprocessor directive to automate the writing of this function
#define glErrorCheck() glErrorCheck(__FILE__, __LINE__)