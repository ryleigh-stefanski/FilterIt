#ifndef PARAM_H
#define PARAM_H
#include <string>

/**
* @class Param
* @brief Class used for storing Filter Parameter name and value pairs
*/
class Param{
    private:
        std::string name;       // Parameter Name
        std::string valuePair;  // Parameter Value
    public:
        Param(); 
        /**
        * @brief creates a new Parameter object
        * @param name Name of the Parameter
        * @param valuePair Value of Parameter
        */
        Param(std::string name, std::string valuePair);
        
        /**
        * @brief Accesses name of the Parameter
        * @return The name of the Parameter
        */
        std::string getName() const;

        /**
        * @brief Allows for changing the name of the Parameter
        * @param newName New Name of the Parameter
        */
        void setName(std::string newName);

        /**
        * @brief Accessor Method for the value of the Parameter
        * @return The Parameter vaue as a std::string
        */
        std::string getValue() const;

        /**
        * @brief Method for changing the value of the Parameter
        * @param newValuePair String representing the new value of the Parameter
        */
        void setValue(std::string newValuePair);

        /**
        * @brief Gets the parameter value as an integer
        * @return The Parameter value as an Integer
        * @throws Error if value cannot be converted to an integer
        */
        int toInt();

        /**
        * @brief Gets the parameter value as a double
        * @return The Parameter value as a Double
        * @throws Error if value cannot be converted to a double
        */
        double toDouble();

        /**
        * @brief Gets the parameter value as a Bool
        * @return The Parameter value as a Bool
        * @throws Error if value cannot be converted to a boolean
        */
        bool toBool();
        ~Param();
};

#endif