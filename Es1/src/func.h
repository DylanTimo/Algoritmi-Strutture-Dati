#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stddef.h>

/** @struct Record
 * @brief Represents a data record with multiple fields.
 *
 * Binary format:
 * - Bytes 0-7: ID (uint64_t)
 * - Bytes 8-11: field1 (uint32_t)
 * - Bytes 12-19: field2 (uint64_t)
 * - Bytes 20-35: field3 (16-byte string)
*/
typedef struct _Record Record; 

/** 
    * @brief Reads a record from a file.
    * @param file Pointer to the input file
    * @param record Pointer to the Record structure to be filled
    * @return 0 on success, -1 on failure
*/
int read_record(FILE *file, Record *record);

/**
    * @brief Writes a record to a file.
    * @param file Pointer to the output file
    * @param record Pointer to the Record structure to be written
    * @return 0 on success, -1 on failure
*/
int write_record(FILE *file, const Record *record);

/**
    * @brief Loads multiple records from a file into an array.
    * @param file Pointer to the input file
    * @param records Pointer to an array of Record pointers to be filled
    * @param count Pointer to a size_t variable to store the number of records loaded
    * @return 0 on success, -1 on failure
*/
int load_records_from_file(FILE *file, Record **records, size_t *count);


/**
    * @brief Saves multiple records from an array to a file.
    * @param file Pointer to the output file
    * @param records Pointer to an array of Record structures to be saved
    * @param count Number of records to save
    * @return 0 on success, -1 on failure
*/
int save_records_to_file(FILE *file, const Record *records, size_t count);

/** 
 * @brief Prints a record to stdout.
 * @param record Pointer to the Record structure to be printed
 */
void print_records(const Record *record, size_t recordCount);



#endif // FUNC_H