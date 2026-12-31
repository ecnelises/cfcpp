/* cf-test
purpose = "Retain the provider namespace and alias chain in a dependent block declaration."
clauses = ["module.import", "dcl.typedef", "temp.res", "temp.inst"]
units = ["units/semantic_block_types.cppm"]
mode = "run"
result = 42
*/
import semantic_block_types;
namespace Model { template<class T> struct Box { int value = 99; }; }
static_assert(Consumer::fresh<int>() == 42);
static_assert(Consumer::unnamed(12) == 12);
static_assert(Consumer::unpack(40) == 42);
int main() { return Consumer::unpack(19) + Consumer::unnamed(21); }
