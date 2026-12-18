
#include <stdio.h>
#include <stdint.h>

#define SIZE 8

typedef struct
{
    uint8_t buffer[SIZE];
    int head;
    int tail;
    int count;
} RingBuffer;

void init(RingBuffer *rb)
{
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

int write_data(RingBuffer *rb, uint8_t data)
{
    if (rb->count == SIZE)
        return 0;

    rb->buffer[rb->head] = data;
    rb->head = (rb->head + 1) & (SIZE - 1);
    rb->count++;

    return 1;
}

int read_data(RingBuffer *rb, uint8_t *data)
{
    if (rb->count == 0)
        return 0;

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) & (SIZE - 1);
    rb->count--;

    return 1;
}

int main()
{
    RingBuffer rb;
    uint8_t data;
    int i;

    uint8_t arr[] = {
        0x41, 0x42, 0x43, 0x44,
        0x45, 0x46, 0x47, 0x48
    };

    uint8_t new_arr[] = {0x49, 0x4A, 0x4B};

    init(&rb);

    printf("\nWriting 8 bytes:\n");

    for (i = 0; i < 8; i++)
    {
        if (write_data(&rb, arr[i]))
            printf("[WRITE] 0x%02X -> OK (count=%d)\n",
                   (unsigned int)arr[i], rb.count);
    }

    printf("\nWriting extra byte:\n");

    if (!write_data(&rb, 0x99))
        printf("[WRITE] 0x99 -> FAIL (buffer full)\n");

    printf("\nReading 3 bytes:\n");

    for (i = 0; i < 3; i++)
    {
        if (read_data(&rb, &data))
            printf("[READ] -> 0x%02X (count=%d)\n",
                   (unsigned int)data, rb.count);
    }

    printf("\nWriting 3 new bytes:\n");

    for (i = 0; i < 3; i++)
    {
        if (write_data(&rb, new_arr[i]))
            printf("[WRITE] 0x%02X -> OK (count=%d)\n",
                   (unsigned int)new_arr[i], rb.count);
    }

    printf("\nReading remaining bytes:\n");

    while (rb.count > 0)
    {
        read_data(&rb, &data);

        printf("[READ] -> 0x%02X (count=%d)\n",
               (unsigned int)data, rb.count);
    }

    printf("Buffer empty: YES\n");

    printf("\nReading from empty buffer:\n");

    if (!read_data(&rb, &data))
        printf("[READ] (empty) -> FAIL (buffer empty)\n");

    return 0;
}
