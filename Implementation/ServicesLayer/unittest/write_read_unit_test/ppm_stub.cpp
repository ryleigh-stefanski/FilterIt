#include "ppm_stub.h"

// Constructor
ppm_stub::ppm_stub() = default;

// Resize the internal vector
void ppm_stub::resize(size_t newSize) {
    ppm.resize(newSize);
}

// Get an element at a specific index
unsigned int ppm_stub::getElement(size_t index) const {
    if (index >= ppm.size()) {
        throw std::out_of_range("Index out of range");
    }
    return ppm[index];
}

// Set an element at a specific index
void ppm_stub::setElement(size_t index, unsigned int value) {
    if (index >= ppm.size()) {
        throw std::out_of_range("Index out of range");
    }
    ppm[index] = value;
}

// Get the size of the vector
size_t ppm_stub::size() const {
    return ppm.size();
}
