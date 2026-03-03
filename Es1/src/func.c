
//#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <func.h>
#include <assert.h>
#include <stdlib.h>

struct _Record{
    uint64_t id;        // 64-bit unsigned integer (little-endian)
    float field1;       // 32-bit float (IEEE 754, little-endian)
    int64_t field2;     // 64-bit signed integer (little-endian)
    char field3[17];    // Stringa di 16 caratteri, terminata da '\0'
};


/** 
 * @brief Reads a record from a file.
 * @param file Pointer to the input file
 * @param record Pointer to the Record structure to be filled
 * @return 0 on success, -1 on failure
*/
int read_record(FILE* file, Record* record) {
    uint8_t buffer[36];  

    // Read 36 byte from file in a single operation
    size_t bytesRead = fread(buffer, 1, 36, file);
    if (bytesRead != 36) {
        return -1;
    }

    // ID (byte 0-7, 64-bit unsigned integer)
    record->id = 0;
    for (int i = 0; i < 8; i++) {
        record->id |= (uint64_t)buffer[i] << (i * 8);
    }

    // field1 (byte 8-11, 32-bit float)
    memcpy(&record->field1, &buffer[8], sizeof(float));

    // field2 (byte 12-19, 64-bit signed integer)
    record->field2 = 0;
    for (int i = 0; i < 8; i++) {
        record->field2 |= (int64_t)buffer[12 + i] << (i * 8);
    }

    // field3 (byte 20-35, string of 16 character  + null terminator)
    memcpy(record->field3, &buffer[20], 16);
    record->field3[16] = '\0';  

    return 0;  // Success
}

/**
 * @brief Writes a record to a file.
 * @param file Pointer to the output file
 * @param record Pointer to the Record structure to be written
 * @return 0 on success, -1 on failure
 */
int write_record(FILE *file, const Record *record) {
    uint8_t buffer[36];

    // ID (byte 0-7, 64-bit unsigned integer)
    for (int i = 0; i < 8; i++) {
        buffer[i] = (uint8_t)((uint64_t)record->id >> (i * 8)) & 0xFF;
    }

    // field1 (byte 8-11, 32-bit float)
    memcpy(&buffer[8], &record->field1, sizeof(float));

    // field2 (byte 12-19, 64-bit signed integer)
    for (int i = 0; i < 8; i++) {
        buffer[12 + i] = (uint8_t)((uint64_t)record->field2 >> (i * 8) & 0xFF);
    }

    // field3 (byte 20-35, string of 16 characters)
    strncpy((char *)&buffer[20], record->field3, 16);


    // Write the buffer to the file
    size_t bytesWritten = fwrite(buffer, 1, 36, file);
    if (bytesWritten != 36) {
        return -1;
    }

    return 0; // Success
}

/**
 * @brief Loads multiple records from a file into an array.
 * @param file Pointer to the input file   
 * @param records Pointer to an array of Record pointers to be filled
 * @param count Pointer to a size_t variable to store the number of records loaded
 * @return 0 on success, -1 on failure
 */
int load_records_from_file(FILE *file, Record **records, size_t *count) {

    if (!file || !records || !count)
        return -1;

    // Determine file size
    fseek(file, 0, SEEK_END);
    long long fileSize = ftell(file);
    if (fileSize <= 0 || fileSize % 36 != 0)
        return -1;
    rewind(file);

    // Calculate the number of records, ensuring it fits in size_t
    unsigned long long numRecords = (unsigned long long)fileSize / 36;
    if(numRecords > SIZE_MAX)
        return -1;
    *count = (size_t)numRecords;
    *records = malloc(*count * sizeof(Record));
    if (!*records)
        return -1;

    // Ensure fileSize fits in size_t for malloc
    unsigned long long fileSizeCheck = (unsigned long long)fileSize;
    if (fileSizeCheck > SIZE_MAX) {
        free(*records);
        return -1;
    }
    uint8_t *buffer = malloc(fileSizeCheck);
    if (!buffer) {
        free(*records);
        return -1;
    }

    // Read all records in a single operation
    if (fread(buffer, 36, *count, file) != *count) {
        free(buffer);
        free(*records);
        return -1;
    }

    // Parse records from buffer
    for (size_t i = 0; i < *count; i++) {
        uint8_t *p = buffer + i * 36;

        memcpy(&(*records)[i].id,     p + 0,  8);
        memcpy(&(*records)[i].field1, p + 8,  4);
        memcpy(&(*records)[i].field2, p + 12, 8);
        memcpy((*records)[i].field3,  p + 20, 16);
        (*records)[i].field3[16] = '\0';
    }

    free(buffer);
    return 0;
}

/**
 * @brief Saves multiple records from an array to a file.
 * @param file Pointer to the output file
 * @param records Pointer to an array of Record structures to be saved
 * @param count Number of records to save
 * @return 0 on success, -1 on failure
 */
int save_records_to_file(FILE *file, const Record *records, size_t count) {

    if (!file || !records)
        return -1;

    uint8_t *buffer = malloc(count * 36);
    if (!buffer)
        return -1;

    for (size_t i = 0; i < count; i++) {
        uint8_t *p = buffer + i * 36;

        memcpy(p + 0,  &records[i].id,     8);
        memcpy(p + 8,  &records[i].field1, 4);
        memcpy(p + 12, &records[i].field2, 8);

        memset(p + 20, 0, 16);  // padding sicuro
        memcpy(p + 20, records[i].field3, 16);
    }

    size_t written = fwrite(buffer, 36, count, file);
    free(buffer);

    return (written == count) ? 0 : -1;
}


/**
 * @brief Prints a record to stdout.
 * @param record Pointer to the Record structure to be printed
 */
void print_records(const Record *record, const size_t recordCount) {
    assert(record != NULL);

    for (size_t i = 0; i < recordCount; i++) {
        printf("ID: %llu, field1: %.2f, field2: %lld, field3: %s\n",
               (unsigned long long)record[i].id,
               record[i].field1,
               (long long)record[i].field2,
               record[i].field3);
    }

    fflush(stdout);
}

