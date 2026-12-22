/* cf-test
purpose = "The limit parameter selects the first two resource bytes in order."
clauses = ["cpp.embed"]
mode = "constexpr"
years = [26]
*/
constexpr unsigned char bytes[] = {
#embed "embed.txt" limit(2)
};
static_assert(sizeof(bytes) == 2 && bytes[0] == 'A' && bytes[1] == 'Z');
