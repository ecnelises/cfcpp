/* cf-test
purpose = "Combine equivalent class, namespace, block extern and member declarations while allowing omissions outside definitions."
clauses = ["dcl.align", "basic.def"]
mode = "constexpr"
*/
struct alignas(8) Block;
struct Block;
struct alignas(4) alignas(8) Block {
    char data;
    alignas(8) static int n;
};
struct Block;
alignas(8) int Block::n = 0;
extern int value;
alignas(8) extern int value;
void check() { extern int value; }
alignas(8) int value = 0;
extern int value;
static_assert(alignof(Block) == 8 && sizeof(Block) == 8);
