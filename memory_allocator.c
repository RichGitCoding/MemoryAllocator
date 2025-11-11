#include <stdio.h>

typedef struct Block
{
  size_t size; //size of the block of memory
  int free; //1 if free, 0 if not  
  struct Block* next;
} Block;


//Create fixed array to act as heap
#define MX_BLOCK_SIZE 1024*1024 //1 MB
char memory_pool[MX_BLOCK_SIZE]; //heap

Block* freeList = NULL; //F


//Initialize memory block 
void init_memory()
{
    freeList = (Block*)memory_pool;
    freeList->size = MX_BLOCK_SIZE - sizeof(Block);
    freeList->free = 1;
    freeList->next = NULL;
    
}

//Implement malloc by finding a free block large enough
// If block is larger than requested, split it
void* my_malloc(size_t size)
{
    Block* curr = freeList;

    while(curr)
    {
        //If free and big enough
        if(curr->free && curr->size >= size)
        {   //if block too big, split
            if (curr->size > size + sizeof(Block))
            {
                Block* new_block = (Block*)((char*)curr + sizeof(Block));
                new_block->size = curr->size - size - sizeof(Block);
                new_block->free = 1;
                new_block->next = curr->next;
                curr->next = new_block;
                curr->size = size;

            }

            curr->free = 0;
            return (char*)curr + sizeof(Block);
        }
        curr = curr->next;

    }
    return NULL;
}

void my_free(void* ptr)
{
    if(!ptr) return;
    

    Block* block = (Block*)((char*)ptr - sizeof(Block));
    block->free = 1;

    Block* curr = freeList;

    while (curr)
    {
        if(curr->free && curr->next && curr->next->free)
        {
            curr->size += sizeof(Block) + curr->next->size;
            curr->next = curr->next->next;
        }
        else 
        {
            curr = curr->next;
        }
    }
    
}


int main(){

    int* arr = (int*)my_malloc(10 * sizeof(int));

    if(arr)
    {
        for (int i = 0; i < 10; i++) arr[i] = i;
    }

    my_free(arr);

    return 0;
}