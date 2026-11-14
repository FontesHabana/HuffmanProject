//
// CLI arguments parsing, flags validation, and help message interface.
//

#ifndef HUFFMANPROJECT_JAVIER_FONTESBASABE_CLI_H
#define HUFFMANPROJECT_JAVIER_FONTESBASABE_CLI_H

/**
 * @brief Operation mode determined by CLI arguments.
 */
typedef enum CliMode {
    MODE_NONE,
    MODE_ARCHIVE,
    MODE_DEARCHIVE,
    MODE_HELP
} CliMode;

/**
 * @brief Holds validated command-line configuration options.
 */
typedef struct CliOptions {
    CliMode mode;
    const char *input_file;
    const char *output_file;
} CliOptions;

/**
 * @brief Parses and validates command-line arguments.
 *
 * Validates that either archive or dearchive is selected (not both or neither),
 * and checks that input (-f) and output (-o) files are provided.
 * All error messages are printed to stderr.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line argument strings.
 * @param out_opts Output structure to store parsed arguments.
 * @return 0 on success, 1 on invalid arguments or missing flags.
 */
int cli_parse_arguments(int argc, char *argv[], CliOptions *out_opts);

/**
 * @brief Prints the CLI help message to standard output (stdout).
 */
void cli_print_help(void);

#endif //HUFFMANPROJECT_JAVIER_FONTESBASABE_CLI_H
