/**
 * @file hibrid_sort_tests.c
 * @brief Test suite for hybrid sorting algorithm
 * @author Dylan Timo
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include <stdint.h>
 #include <stddef.h>
 #include "unity.h"
 #include "IbridAlg.h"
 #include "func.h"

#define TEST_FILE_IN "test_records.bin"
#define TEST_FILE_OUT "sorted_records.bin"

// Global test data
static Record *records;


struct _Record {
    uint64_t id;        // 64-bit unsigned integer (little-endian)
    float field1;       // 32-bit float (IEEE 754, little-endian)
    int64_t field2;     // 64-bit signed integer (little-endian)
    char field3[17];    // Stringa di 16 caratteri, terminata da '\0'
};


 void setUp(void){

    
    records = (Record *)malloc((5 * sizeof(Record)));



    records[0].id = 1;
    records[0].field1 = 5.0f;
    records[0].field2 = 30;
    strncpy(records[0].field3, "z_First", 17);

    records[1].id = 2;
    records[1].field1 = 4.0f;
    records[1].field2 = 20;
    strncpy(records[1].field3, "x_Second", 17);

    records[2].id = 3;
    records[2].field1 = 3.0f;
    records[2].field2 = 40;
    strncpy(records[2].field3, "y_Third", 17);

    records[3].id = 4;
    records[3].field1 = 2.0f;
    records[3].field2 = 10;
    strncpy(records[3].field3, "c_Fourth", 17);

    records[4].id = 5;
    records[4].field1 = 1.0f;
    records[4].field2 = 50;
    strncpy(records[4].field3, "b_Fifth", 17);

    FILE *file = fopen(TEST_FILE_IN, "w");

    TEST_ASSERT_EQUAL_INT(0, save_records_to_file(file, records, 5));
    fclose(file);
    remove(TEST_FILE_OUT);
 }

 void tearDown(void){
    free(records);
    remove(TEST_FILE_IN);
    remove(TEST_FILE_OUT);
 }

static void test_get_compar() {
    int (*compar)(const void *, const void *) = get_compar(1);
    TEST_ASSERT_NOT_NULL(compar);
    TEST_ASSERT_LESS_OR_EQUAL_INT(-1, compar((void*)&records[0], (void*)&records[1]));
    TEST_ASSERT_GREATER_OR_EQUAL_INT(1, compar((void*)&records[1], (void*)&records[0]));
    TEST_ASSERT_EQUAL_INT(compar((void*)&records[0], (void*)&records[0]), 0);

    compar = get_compar(2);
    TEST_ASSERT_NOT_NULL(compar);
    TEST_ASSERT_LESS_OR_EQUAL_INT(-1, compar((void*)&records[4], (void*)&records[3]));
    TEST_ASSERT_GREATER_OR_EQUAL_INT(1, compar((void*)&records[3], (void*)&records[4]));
    TEST_ASSERT_EQUAL_INT(compar((void*)&records[2], (void*)&records[2]), 0);

    compar = get_compar(3);
    TEST_ASSERT_NOT_NULL(compar);
    TEST_ASSERT_LESS_OR_EQUAL_INT(-1, compar((void*)&records[1], (void*)&records[0]));
    TEST_ASSERT_GREATER_OR_EQUAL_INT(1, compar((void*)&records[0], (void*)&records[1]));
    TEST_ASSERT_EQUAL_INT(compar((void*)&records[3], (void*)&records[3]), 0);

    compar = get_compar(4);
    TEST_ASSERT_NOT_NULL(compar);
    TEST_ASSERT_LESS_OR_EQUAL_INT(-1, compar((void*)&records[4], (void*)&records[2]));
    TEST_ASSERT_GREATER_OR_EQUAL_INT(1, compar((void*)&records[2], (void*)&records[4]));
    TEST_ASSERT_EQUAL_INT(compar((void*)&records[1], (void*)&records[1]), 0);
}

static void test_swap_records(void) {
  
    free(records);
    records = (Record *)malloc((3 * sizeof(Record)));

    records[0].id = 1;
    records[0].field1 = 1.0f;
    records[0].field2 = 10;
    strncpy(records[0].field3, "First", 17);

    records[1].id = 2;
    records[1].field1 = 2.0f;
    records[1].field2 = 20;
    strncpy(records[1].field3, "Second", 17);

    records[2].id = 3;
    records[2].field1 = 3.0f;
    records[2].field2 = 30;
    strncpy(records[2].field3, "Third", 17);

    swap_records((void *)records, sizeof(Record), 0, 2);

    TEST_ASSERT_EQUAL_UINT64(3, records[0].id);
    TEST_ASSERT_EQUAL_FLOAT(3.0f, records[0].field1);
    TEST_ASSERT_EQUAL_INT64(30, records[0].field2);
    TEST_ASSERT_EQUAL_STRING("Third", records[0].field3);

    TEST_ASSERT_EQUAL_UINT64(1, records[2].id);
    TEST_ASSERT_EQUAL_FLOAT(1.0f, records[2].field1);
    TEST_ASSERT_EQUAL_INT64(10, records[2].field2);
    TEST_ASSERT_EQUAL_STRING("First", records[2].field3);
}

static void test_partition(void) {

    size_t pivot_index = partition((void *)records, 0, 4, sizeof(Record), get_compar(2));
/*
    TEST_ASSERT_LESS_THAN_FLOAT(records[0].field1, records[pivot_index].field1);
    TEST_ASSERT_LESS_THAN_FLOAT(records[1].field1, records[pivot_index].field1);
    TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(records[2].field1, records[pivot_index].field1);
    TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(records[3].field1, records[pivot_index].field1);
    TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(records[4].field1, records[pivot_index].field1);
*/
    for(size_t i = 0; i < pivot_index; i++){
        TEST_ASSERT_LESS_OR_EQUAL_FLOAT(records[pivot_index].field1, records[i].field1);
    }
    for(size_t i = pivot_index + 1; i < 5; i++){
        TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(records[pivot_index].field1, records[i].field1);
    }
  }


static void test_read_record(void) {

    FILE *file = fopen(TEST_FILE_IN, "r");
    Record record;

    int result = read_record(file, &record);
    TEST_ASSERT_EQUAL_INT(0, result);
    TEST_ASSERT_EQUAL_UINT64(1, record.id);
    TEST_ASSERT_EQUAL_FLOAT(5.0f, record.field1);
    TEST_ASSERT_EQUAL_INT64(30, record.field2);
    TEST_ASSERT_EQUAL_STRING("z_First", record.field3);

    fclose(file);

}

static void test_write_record(void) {

    Record record;
    record.id = 10;
    record.field1 = 9.0f;
    record.field2 = 80;
    strncpy(record.field3, "TestRecord", 17);

    FILE *file = fopen("temp_record.bin", "w");

    int result = write_record(file, &record); // non si può 
    TEST_ASSERT_EQUAL_INT(0, result);

    fclose(file);

    file = fopen("temp_record.bin", "r");
    Record read_back;
    result = read_record(file, &read_back);
    TEST_ASSERT_EQUAL_INT(0, result);
    TEST_ASSERT_EQUAL_UINT64(10, read_back.id);
    TEST_ASSERT_EQUAL_FLOAT(9.0f, read_back.field1);
    TEST_ASSERT_EQUAL_INT64(80, read_back.field2);
    TEST_ASSERT_EQUAL_STRING("TestRecord", read_back.field3);

    fclose(file);
    remove("temp_record.bin");
}

static void test_hybridsort_empty_array(void) {
    Record *recordNull = NULL;
    hybridsort((void *) recordNull, 0, sizeof(Record), 2, get_compar(1));
    TEST_ASSERT_NULL(recordNull);
}

static void test_hybridsort_by_id(void) {

    hybridsort((void *)records, 5, sizeof(Record), 2, get_compar(1));

    TEST_ASSERT_EQUAL_UINT64(1, records[0].id);
    TEST_ASSERT_EQUAL_UINT64(2, records[1].id);
    TEST_ASSERT_EQUAL_UINT64(3, records[2].id);
    TEST_ASSERT_EQUAL_UINT64(4, records[3].id);
    TEST_ASSERT_EQUAL_UINT64(5, records[4].id);
}

static void test_hybridsort_by_field1(void) {

    hybridsort((void *)records, 5, sizeof(Record), 2, get_compar(2));

    TEST_ASSERT_EQUAL_FLOAT(1.0f, records[0].field1);
    TEST_ASSERT_EQUAL_FLOAT(2.0f, records[1].field1);
    TEST_ASSERT_EQUAL_FLOAT(3.0f, records[2].field1);
    TEST_ASSERT_EQUAL_FLOAT(4.0f, records[3].field1);
    TEST_ASSERT_EQUAL_FLOAT(5.0f, records[4].field1);

}

static void test_hybridsort_by_field2(void) {

    hybridsort((void *)records, 5, sizeof(Record), 2, get_compar(3));

    TEST_ASSERT_EQUAL_INT64(10, records[0].field2);
    TEST_ASSERT_EQUAL_INT64(20, records[1].field2);
    TEST_ASSERT_EQUAL_INT64(30, records[2].field2);
    TEST_ASSERT_EQUAL_INT64(40, records[3].field2);
    TEST_ASSERT_EQUAL_INT64(50, records[4].field2);
}

static void test_hybridsort_by_field3(void) {

    hybridsort((void *)records, 5, sizeof(Record), 2, get_compar(4));

    TEST_ASSERT_EQUAL_STRING("b_Fifth", records[0].field3);
    TEST_ASSERT_EQUAL_STRING("c_Fourth", records[1].field3);
    TEST_ASSERT_EQUAL_STRING("x_Second", records[2].field3);
    TEST_ASSERT_EQUAL_STRING("y_Third", records[3].field3);
    TEST_ASSERT_EQUAL_STRING("z_First", records[4].field3);
}


/**
 * @brief Test sorting records from a file.
 *        A TEST_FILE_OUT is generated and then read to verify correctness.
 */
static void test_sort_records_by_id(void) {
    FILE *infile = fopen(TEST_FILE_IN, "r");
    FILE *outfile = fopen(TEST_FILE_OUT, "w");

    sort_records(infile, outfile, 1, 2);
    fflush(stdout);

    fclose(infile);
    fclose(outfile);

    Record *sorted_records = NULL;
    size_t count = 0;

    infile = fopen(TEST_FILE_OUT, "r");
    TEST_ASSERT_EQUAL_INT(0, load_records_from_file(infile, &sorted_records, &count));

    fclose(infile);

    uint64_t expected_ids[5];
    expected_ids[0] = sorted_records[0].id;
    expected_ids[1] = sorted_records[1].id;
    expected_ids[2] = sorted_records[2].id;
    expected_ids[3] = sorted_records[3].id;
    expected_ids[4] = sorted_records[4].id;
    free(sorted_records);

    TEST_ASSERT_EQUAL_size_t(5, count);
    TEST_ASSERT_EQUAL_UINT64(1, expected_ids[0]);
    TEST_ASSERT_EQUAL_UINT64(2, expected_ids[1]);
    TEST_ASSERT_EQUAL_UINT64(3, expected_ids[2]);
    TEST_ASSERT_EQUAL_UINT64(4, expected_ids[3]);
    TEST_ASSERT_EQUAL_UINT64(5, expected_ids[4]);
}

static void test_sort_records_by_field1(void) {
    FILE *infile = fopen(TEST_FILE_IN, "r");
    FILE *outfile = fopen(TEST_FILE_OUT, "w");

    sort_records(infile, outfile, 2, 2);
    fflush(stdout);

    fclose(infile);
    fclose(outfile);

    Record *sorted_records = NULL;
    size_t count = 0;
    infile = fopen(TEST_FILE_OUT, "r");
    TEST_ASSERT_EQUAL_INT(0, load_records_from_file(infile, &sorted_records, &count));
    fclose(infile);

    float expected_field1[5];
    expected_field1[0] = sorted_records[0].field1;
    expected_field1[1] = sorted_records[1].field1;
    expected_field1[2] = sorted_records[2].field1;
    expected_field1[3] = sorted_records[3].field1;
    expected_field1[4] = sorted_records[4].field1;
    free(sorted_records);

    TEST_ASSERT_EQUAL_size_t(5, count);
    TEST_ASSERT_EQUAL_FLOAT(1, expected_field1[0]);
    TEST_ASSERT_EQUAL_FLOAT(2, expected_field1[1]);
    TEST_ASSERT_EQUAL_FLOAT(3, expected_field1[2]);
    TEST_ASSERT_EQUAL_FLOAT(4, expected_field1[3]);
    TEST_ASSERT_EQUAL_FLOAT(5, expected_field1[4]);
}

static void test_sort_records_by_field2(void) {
    FILE *infile = fopen(TEST_FILE_IN, "r");
    FILE *outfile = fopen(TEST_FILE_OUT, "w");

    sort_records(infile, outfile, 3, 2);
    fflush(stdout);

    fclose(infile);
    fclose(outfile);

    Record *sorted_records = NULL;
    size_t count = 0;
    infile = fopen(TEST_FILE_OUT, "r");
    TEST_ASSERT_EQUAL_INT(0, load_records_from_file(infile, &sorted_records, &count));
    fclose(infile);

    int64_t expected_field2[5];
    expected_field2[0] = sorted_records[0].field2;
    expected_field2[1] = sorted_records[1].field2;
    expected_field2[2] = sorted_records[2].field2;
    expected_field2[3] = sorted_records[3].field2;
    expected_field2[4] = sorted_records[4].field2;
    free(sorted_records);

    TEST_ASSERT_EQUAL_size_t(5, count);
    TEST_ASSERT_EQUAL_UINT64(10, expected_field2[0]);
    TEST_ASSERT_EQUAL_UINT64(20, expected_field2[1]);
    TEST_ASSERT_EQUAL_UINT64(30, expected_field2[2]);
    TEST_ASSERT_EQUAL_UINT64(40, expected_field2[3]);
    TEST_ASSERT_EQUAL_UINT64(50, expected_field2[4]);
}

static void test_sort_records_by_field3(void) {
    FILE *infile = fopen(TEST_FILE_IN, "r");
    FILE *outfile = fopen(TEST_FILE_OUT, "w");

    sort_records(infile, outfile, 4, 2);
    fflush(stdout);

    fclose(infile);
    fclose(outfile);

    Record *sorted_records = NULL;
    size_t count = 0;
    infile = fopen(TEST_FILE_OUT, "r");

    TEST_ASSERT_EQUAL_INT(0, load_records_from_file(infile, &sorted_records, &count));

    fclose(infile);

    char expected_field3[5][17];
    strcpy(expected_field3[0], sorted_records[0].field3);
    strcpy(expected_field3[1], sorted_records[1].field3);
    strcpy(expected_field3[2], sorted_records[2].field3);
    strcpy(expected_field3[3], sorted_records[3].field3);
    strcpy(expected_field3[4], sorted_records[4].field3);
    free(sorted_records);

    TEST_ASSERT_EQUAL_size_t(5, count);
    TEST_ASSERT_EQUAL_STRING("b_Fifth", expected_field3[0]);
    TEST_ASSERT_EQUAL_STRING("c_Fourth", expected_field3[1]);
    TEST_ASSERT_EQUAL_STRING("x_Second", expected_field3[2]);
    TEST_ASSERT_EQUAL_STRING("y_Third", expected_field3[3]);
    TEST_ASSERT_EQUAL_STRING("z_First", expected_field3[4]);
    //free(sorted_records);
}

static void test_sort_records_k_zero(void) {
    FILE *infile = fopen(TEST_FILE_IN, "r");
    FILE *outfile = fopen(TEST_FILE_OUT, "w");

    sort_records(infile, outfile, 1, 0); 
    fflush(stdout);

    fclose(infile);
    fclose(outfile);

    Record *sorted_records = NULL;
    size_t count = 0;

    infile = fopen(TEST_FILE_OUT, "r");
    TEST_ASSERT_EQUAL_INT(0, load_records_from_file(infile, &sorted_records, &count));

    fclose(infile);

    TEST_ASSERT_EQUAL_size_t(5, count);
    TEST_ASSERT_EQUAL_UINT64(1, sorted_records[0].id);
    TEST_ASSERT_EQUAL_UINT64(2, sorted_records[1].id);
    TEST_ASSERT_EQUAL_UINT64(3, sorted_records[2].id);
    TEST_ASSERT_EQUAL_UINT64(4, sorted_records[3].id);
    TEST_ASSERT_EQUAL_UINT64(5, sorted_records[4].id);

    free(sorted_records);
}

static void test_sort_records_k_large(void) {
    FILE *infile = fopen(TEST_FILE_IN, "r");
    FILE *outfile = fopen(TEST_FILE_OUT, "w");

    sort_records(infile, outfile, 2, 10); 
    fflush(stdout);

    fclose(infile);
    fclose(outfile);

    Record *sorted_records = NULL;
    size_t count = 0;

    infile = fopen(TEST_FILE_OUT, "r");
    TEST_ASSERT_EQUAL_INT(0, load_records_from_file(infile, &sorted_records, &count));

    fclose(infile);

    TEST_ASSERT_EQUAL_size_t(5, count);
    TEST_ASSERT_EQUAL_UINT64(1, sorted_records[0].field1);
    TEST_ASSERT_EQUAL_UINT64(2, sorted_records[1].field1);
    TEST_ASSERT_EQUAL_UINT64(3, sorted_records[2].field1);
    TEST_ASSERT_EQUAL_UINT64(4, sorted_records[3].field1);
    TEST_ASSERT_EQUAL_UINT64(5, sorted_records[4].field1);
    free(sorted_records);
}

  int main(void) {
      UNITY_BEGIN();
  
      RUN_TEST(test_get_compar);
      RUN_TEST(test_swap_records);
      RUN_TEST(test_partition);
      RUN_TEST(test_read_record);
      RUN_TEST(test_write_record);

      RUN_TEST(test_hybridsort_empty_array);
      RUN_TEST(test_hybridsort_by_id);
      RUN_TEST(test_hybridsort_by_field1);
      RUN_TEST(test_hybridsort_by_field2);
      RUN_TEST(test_hybridsort_by_field3);

      RUN_TEST(test_sort_records_by_id);
      RUN_TEST(test_sort_records_by_field1);
      RUN_TEST(test_sort_records_by_field2); 
      RUN_TEST(test_sort_records_by_field3);

      RUN_TEST(test_sort_records_k_zero);
      RUN_TEST(test_sort_records_k_large);

      return UNITY_END();
  }