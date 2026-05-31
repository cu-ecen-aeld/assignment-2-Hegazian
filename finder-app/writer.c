#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // Setup syslog logging using the LOG_USER facility
    openlog("writer", LOG_PID, LOG_USER);

    // Validate parameters (expects utility name, file path, text string)
    if (argc != 3) {
        syslog(LOG_ERR, "Error: Invalid number of arguments. Expected 2, got %d", argc - 1);
        fprintf(stderr, "Usage: %s <file> <string>\n", argv[0]);
        closelog();
        return 1;
    }

    char *writefile = argv[1];
    char *writestr = argv[2];

    // Open file for writing
    FILE *file = fopen(writefile, "w");
    if (file == NULL) {
        syslog(LOG_ERR, "Error: Could not open or create file %s", writefile);
        perror("File opening error occurred");
        closelog();
        return 1;
    }

    // Log the action with LOG_DEBUG level as required by specs
    syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

    // Write string to file
    if (fprintf(file, "%s", writestr) < 0) {
        syslog(LOG_ERR, "Error: Failed writing data content to %s", writefile);
        fclose(file);
        closelog();
        return 1;
    }

    // Wrap up operations cleanly
    fclose(file);
    closelog();
    return 0;
}