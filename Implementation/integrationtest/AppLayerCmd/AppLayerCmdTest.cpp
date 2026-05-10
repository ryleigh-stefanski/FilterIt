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
#include "IJPEG_Writer.h"
#include "IJPEG_Reader.h"
#include <fstream>
#include <cassert>
#include "Cmd.h"      
#include <Message.h>

bool fileExists(const std::string& path) {
    struct stat buffer;
    return (stat(path.c_str(), &buffer) == 0);
}

int fake_main(int argc, const char* argv[]) {

using ml = Message::Level;

    if (argc < 7 || argc > 8) {
        Message::logMessage(ml::ERROR, 0, "Incorrect number of arguments.");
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
            return EXIT_FAILURE;
        }
    }

    // Check if required arguments are provided
    if (infile.empty()) {
        Message::logMessage(ml::ERROR, 0, "Missing required argument: -infile.");
        return EXIT_FAILURE;
    }
    if (outfile.empty()) {
        Message::logMessage(ml::ERROR, 0, "Missing required argument: -outfile.");
        return EXIT_FAILURE;
    }
    if (cmds.empty()) {
        Message::logMessage(ml::ERROR, 0, "Missing required argument: -cmds.");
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

int main(){
    std::ofstream cmdsfile("test_commands.txt");
    assert(cmdsfile.is_open());
    cmdsfile << "apply sharpen\n";
    cmdsfile << "set zoom factor 2\n";
    cmdsfile << "apply zoom\n";
    cmdsfile.close();

    // 2. Execute main flow
    const char* argv[] = {
        "./FilterIt",
        "-infile", "ada.jpg",
        "-outfile", "test_output.jpg",
        "-cmds", "test_commands.txt"
    };

    int argc = 7;
    try {
        fake_main(argc, argv); 
    }
    catch (const std::exception& e) {
        std::cerr << "Integration test failed: " << e.what() << std::endl;
        return EXIT_FAILURE;

    }

    std::ifstream outfile("test_output.jpg");
    assert(outfile.is_open() && "Output file not created!");
    std::cout << "Integration test passed!" << std::endl;

    remove("test_input.jpg");
    remove("test_output.jpg");
    remove("test_commands.txt");
}
