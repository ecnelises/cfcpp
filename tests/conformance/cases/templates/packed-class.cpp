/* cf-test
purpose = "Delayed class definitions retain their packing across instantiation."
clauses = ["temp.inst", "cpp.pragma"]
mode = "run"
result = 42
*/
#pragma pack(push, 2)
template<class T> struct Message { char tag; T value; char end; };
#pragma pack(pop)
static_assert(sizeof(Message<long long>) == 12);
static_assert(alignof(Message<int>) == 2);
int main() {
  Message<long long> m{1, 38, 3};
  return int(m.value + m.tag + m.end);
}
