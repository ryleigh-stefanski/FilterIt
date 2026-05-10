#ifndef FRAME_H
#define FRAME_H

#include "IFrame.h"
#include "string"

class Param;

/**
* @class Frame
* @brief Class that defines the behaviors of the Frame Filter.
* @brief Allows the user to apply a border of specified color and thickness to an image
*/
class Frame : public IFrame {
public:
	/**
	* @brief Allows external methods to access the one Instance of the filter
	* @return A IFilter pointer to either the already existing instance of Frame, or a newly created Instance of Frame
	*/
	static IFilter* Instance();

	/**
	* @brief Allows for the changing of the parameter values for Frame (Thickness, Color)
	* @param param Param object containing the new value for the indicated Parameter, name property should be one of Thickness or Color
	*/
	void setParameter(Param* param);

	/**
	* @brief Applies the Frame filter to the indicated image
	* @param image An IPPM_Image pointer to the file being edited
	*/
	void apply(IPPM_Image* image);

	/**
	* @brief Reverts the parameter values of Frame to their default
	* @brief Thickness defaults to 3 px and color to #000000
	*/
	void revert();

	~Frame(void);
protected:
	Frame(void);
private:
	static IFilter* _instance;	// Stores the instance of Frame being used in this run
	Param* _thickness;			// Thickness of the border
	Param* _color;				// Color of the border

	/**
	* @brief Helper method for converting portions of inputted hexcode into unsigned char values for IPPM image
	* @param hex String containing the hex value to be converted into an integer.
	* @returns A unsigned char (8-bit value) containing the equivalent hex value for use with setPixel in IPPM_Image.
	*/
	unsigned char hexToChar(std::string hex);
};

#endif // !FRAME_H
