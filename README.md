# FilterIt
---
## Overview

**FilterIt** is a command-line tool designed to apply a series of filters to an image. The user provides an existing input JPEG file, a desired output JPEG file, and a command file containing the filters to be applied to the image. FilterIt will process the image step by step, applying each filter in the order specified by the user. Filters can be applied multiple times to the same image, and some filters may accept optional parameters to customize the effect.
## Features

- Apply filters such as sharpen, zoom, crop, vignette, black and white, negative, etc.
- Filters can be applied multiple times, and some filters accept parameters (e.g., zoom factor, crop dimensions).
- Handles the input and output of JPEG images and provides traceability by generating intermediate image files in PPM format.
- The program is not interactive and operates solely via the command line.
- The system can handle errors gracefully, printing warnings when invalid commands or parameters are encountered while continuing with valid ones.

## Usage

### Command-Line Arguments

The program expects 3 arguments:

1. `-infile <filename>`: Specifies the input JPEG file. This file must exist and be in JPEG format.
2. `-outfile <filename>`: Specifies the output file. This file must not exist before the program is run.
3. `-cmds <filename>`: A command file that contains the filters to be applied to the image. The file uses a simple command syntax.

### Example

```bash
FilterIt -infile input.jpg -outfile output.jpg -cmds commands.txt
```

This will:

- Read `input.jpg`
- Apply a series of filters specified in `commands.txt`
- Save the result to `output.jpg`

### Command File Syntax

The command file consists of a series of commands, each on its own line. The possible commands are:

- **apply <filter name>**: Applies the specified filter to the image.
- **set <filter name> <parameter name> <parameter value>**: Sets a parameter for a filter before applying it.
- **revert <filter name>**: Reverts all parameters for the filter to their default values.

Example command file (`commands.txt`):

```bash
apply sharpen
set zoom factor 3
apply zoom
set crop left 0.5
set crop right 0.3
apply crop
revert crop
set crop bottom 0.2
apply crop
```

This sequence of commands will:

1. Apply the sharpen filter.
2. Set the zoom factor to 3 and apply the zoom filter.
3. Set the left and right crop parameters and apply the crop filter.
4. Revert the crop settings to defaults.
5. Set the bottom crop parameter and apply the crop filter again.

### Tracing (Optional)

If the user wants to track the intermediate steps, they can include the `-t` flag when running the program. This will generate PPM files for each stage of the process. These files will be saved in the current directory.

Example:

```bash
FilterIt -infile input.jpg -outfile output.jpg -cmds commands.txt -t
```

This will generate files like `original.ppm`, `1postsharpen.ppm`, `2postzoom.ppm`, etc., showing the image at each stage.

## Error Handling

- If the input file (`-infile`) does not exist, the program will terminate with an error message like:
  ```
  The infile <filename> does not exist. Please rerun with a valid picture file.
  ```
- If the output file (`-outfile`) already exists, the program will terminate with a message like:
  ```
  The outfile <filename> already exists. Please rerun after moving or renaming the existing file, or choosing a new name for the outfile.
  ```
- If a filter or parameter is invalid in the command file, an error message will be printed to `stderr`, but the program will continue processing the valid commands.

## Filter Command Syntax

The syntax for commands in the command file follows this structure:

```
<CMD FILE> ::= { <CMD> }*
<CMD> ::= ( <APPLY CMD> | <SET CMD> | <REVERT CMD> ) <NEWLINE>
<APPLY CMD> ::= "apply" <FILTER NAME>
<SET CMD> ::= "set" <FILTER NAME> <PARAM NAME> <PARAM VALUE>
<REVERT CMD> ::= "revert" <FILTER NAME>
```
---
###### Powered by caffeine and lambda functions.
> Team Blaze
