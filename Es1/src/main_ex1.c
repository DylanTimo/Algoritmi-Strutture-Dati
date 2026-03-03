#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "IbridAlg.h"
#include "func.h"


int main(int argc, char *argv[]) {

  if (argc < 5) {
      printf("Usage: ordered_array_main <input_file> <output_file> <field> <k>\n");
      return EXIT_FAILURE;
  }

  remove(argv[2]);

  // <input_file> <output_file> <field> <k>
    if (argc < 5) {
        printf("Usage: ordered_array_main <file_name>\n");
        return EXIT_FAILURE;
    }

    FILE *infile = fopen(argv[1], "r");
    FILE *outfile = fopen(argv[2], "w");
    size_t field = (size_t)atoi(argv[3]);
    size_t k = (size_t)atoi(argv[4]);

    if (!infile || !outfile) {
      perror("fopen");
      return EXIT_FAILURE;
    }

    sort_records(infile, outfile, field, k);

    fclose(infile);
    fclose(outfile);

    return EXIT_SUCCESS;
}