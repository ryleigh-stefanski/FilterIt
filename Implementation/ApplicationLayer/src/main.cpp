#include <iostream>
#include <string>
#include <cstdlib>
#include <sys/stat.h> 
#include "Message.h"  
#include "ReadCmd.h"  
#include "IIOFactory.h" 
#include "IImageReader.h"
#include "IImageWriter.h"
#include "IPPM_Image.h" 
#include "ICmd.h" 

using ml = Message::Level;

void printHelp() {
    std::cout << "\n--------------------------------------------------------------\n";
    std::cout << "FilterIt: Apply a series of filters to an image file.\n"
        << "Usage: FilterIt -infile <input_filename> -outfile <output_filename> -cmds <command_filename> [-t]\n\n"
        << "Arguments:\n"
        << "  -infile   <input_filename>   Specifies the input image file in JPEG format. Must exist.\n"
        << "  -outfile  <output_filename>  Specifies the output image file in JPEG format. Must not exist.\n"
        << "  -cmds     <command_filename> Specifies a text file containing the list of filters to apply.\n"
        << "  -t                         (Optional) Enables tracing mode, generating intermediate PPM files.\n\n"
        << "Description:\n"
        << "  FilterIt applies a sequence of filters to a JPEG image as specified in the command file.\n"
        << "  The result is saved as a new JPEG file.\n\n"
        << "Examples:\n"
        << "  FilterIt -infile input.jpg -outfile output.jpg -cmds commands.txt\n"
        << "  FilterIt -cmds commands.txt -outfile output.jpg -infile input.jpg -t\n\n"
        << "Command File Syntax (BNF):\n"
        << "  <CMD FILE> ::= { <CMD> }*\n"
        << "  <CMD> ::= ( <APPLY CMD> | <SET CMD> | <REVERT CMD> ) <NEWLINE>\n"
        << "  <APPLY CMD> ::= \"apply\" <FILTER NAME>\n"
        << "  <SET CMD> ::= \"set\" <FILTER NAME> <PARAM NAME> <PARAM VALUE>\n"
        << "  <REVERT CMD> ::= \"revert\" <FILTER NAME>\n\n"
        << "Examples of Filters:\n"
        << "  - sharpen\n"
        << "  - zoom (with optional parameter: factor)\n"
        << "  - crop (with optional parameters: left, right, top, bottom)\n"
        << "  - black_and_white\n"
        << "  - negative\n"
        << "  - annotate (e.g., add text to the image)\n"
        << "\n--------------------------------------------------------------\n";
}

// Helper function to check if a file exists
bool fileExists(const std::string& path) {
    struct stat buffer;
    return (stat(path.c_str(), &buffer) == 0);
}

int main(int argc, char* argv[]) {
    // Validate the number of arguments
    if (argc < 7 || argc > 8) {
        Message::logMessage(ml::ERROR, 0, "Incorrect number of arguments.");
        printHelp();
        return EXIT_FAILURE;
    }

    // Parse arguments
    std::string infile, outfile, cmds;
    bool trace = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-infile" && i + 1 < argc) {
            infile = argv[++i];
        }
        else if (arg == "-outfile" && i + 1 < argc) {
            outfile = argv[++i];
        }
        else if (arg == "-cmds" && i + 1 < argc) {
            cmds = argv[++i];
        }
        else if (arg == "-t") {
            trace = true;
        }
        else {
            Message::logMessage(ml::ERROR, 0, "Unrecognized argument: " + arg);
            printHelp();
            return EXIT_FAILURE;
        }
    }

    // Check if required arguments are provided
    if (infile.empty()) {
        Message::logMessage(ml::ERROR, 0, "Missing required argument: -infile.");
        printHelp();
        return EXIT_FAILURE;
    }
    if (outfile.empty()) {
        Message::logMessage(ml::ERROR, 0, "Missing required argument: -outfile.");
        printHelp();
        return EXIT_FAILURE;
    }
    if (cmds.empty()) {
        Message::logMessage(ml::ERROR, 0, "Missing required argument: -cmds.");
        printHelp();
        return EXIT_FAILURE;
    }

    // Validate infile existence
    if (!fileExists(infile)) {
        Message::logMessage(ml::ABORT, 0, "The infile " + infile + " does not exist. Please rerun with a valid picture file.");
    }

    // Validate outfile non-existence
    if (fileExists(outfile)) {
        Message::logMessage(ml::ABORT, 0, "The outfile " + outfile + " already exists. Please rerun after moving or renaming the existing file, or choosing a new name for the outfile.");
    }

    // Validate cmds file existence
    if (!fileExists(cmds)) {
        Message::logMessage(ml::ABORT, 0, "The command file " + cmds + " does not exist. Please rerun with a valid command file.");
    }

    // Log information on valid input
    Message::logMessage(ml::DIAGNOSTIC, 0, "All input arguments validated successfully.");

    // Proceed with processing
    try {
        // Set up the factory and initialize components
        IIOFactory* ioFactory(IIOFactory::newIOFactory());
        IImageReader* reader(ioFactory->createJPEGReader());
        IImageWriter* writer(ioFactory->createJPEGWriter());

        // Read the image

        IPPM_Image* image(reader->readImage(infile));

        // Parse and execute commands
        ReadCmd readCmd(cmds, image);
        while (ICmd* cmd = readCmd.getCmd()) {
            cmd->execute();
            if (trace) {
                static int traceCount = 0;
                std::string traceFile = std::to_string(++traceCount) + "trace.ppm";
                writer->saveImg(traceFile, image);
                Message::logMessage(ml::DIAGNOSTIC, 0, "Trace file generated: " + traceFile);
            }
            delete cmd; // Clean up the command after execution
        }

        // Write the final output
        writer->saveImg(outfile, image);
        Message::logMessage(ml::DIAGNOSTIC, 0, "Output written to " + outfile);

        // Clean up
        delete reader;
        delete writer;
        delete ioFactory;
        delete image;

    }
    catch (const std::exception& e) {
        Message::logMessage(ml::ABORT, 0, "An error occurred during processing: " + std::string(e.what()));
    }

    return EXIT_SUCCESS;
}
