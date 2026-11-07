//
// Bit-level input/output operations (reading and writing individual bits to/from files/streams).
//

#ifndef HUFFMANPROJECT_JAVIER_FONTESBASABE_BIT_IO_H
#define HUFFMANPROJECT_JAVIER_FONTESBASABE_BIT_IO_H
#include <stdint.h>
#include <stdio.h>

typedef struct BitWriter {
    FILE *file;
    uint8_t buffer;
    size_t bit_count;
    size_t byte_total;
} BitWriter;

typedef struct BitReader {
    FILE *file;
    uint8_t buffer;
    size_t bit_count;
} BitReader;

int bit_writer_init(BitWriter* writer, FILE* file);

int bit_writer_write_bit(BitWriter* writer, uint8_t bit);

int bit_writer_write_code(BitWriter* writer, const char* code);

int bit_writer_flush(BitWriter* writer);


int bit_reader_init(BitReader* reader, FILE* file);

int bit_reader_read_bit(BitReader* reader, uint8_t* bit);




#endif //HUFFMANPROJECT_JAVIER_FONTESBASABE_BIT_IO_H
