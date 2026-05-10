#ifndef PPM_STUB_H
#define PPM_STUB_H

#include <vector>
#include <stdexcept>

class ppm_stub {
public:
    // Constructor
    ppm_stub();

    // Resize the internal vector
    void resize(size_t newSize);

    // Get an element at a specific index
    unsigned int getElement(size_t index) const;

    // Set an element at a specific index
    void setElement(size_t index, unsigned int value);

    // Get the size of the vector
    size_t size() const;

private:
    std::vector<unsigned int> ppm;
};

#endif // PPM_STUB_H
