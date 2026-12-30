// Header-defined data must have one address even when the two
// translation units are compiled with different Windows compilers.
struct Id {
  int high, low;
};
extern "C" const Id __declspec(selectany) key = {17, 19};
__declspec(selectany) int counter = 1;
extern const int offset;
__declspec(selectany) const int offset = 3;
extern __declspec(selectany) int slot;
int slot = 1;
struct Table {
  static int index;
};
__declspec(selectany) int Table::index = 1;

#ifdef PROVIDER
const Id *get_key() { return &key; }
int *get_counter() { return &counter; }
const int *get_offset() { return &offset; }
int *get_slot() { return &slot; }
int *get_index() { return &Table::index; }
#else
const Id *get_key();
int *get_counter();
const int *get_offset();
int *get_slot();
int *get_index();
int main() {
  if (get_key() != &key || get_counter() != &counter ||
      get_offset() != &offset || get_slot() != &slot ||
      get_index() != &Table::index)
    return 1;
  return key.high + key.low + counter + offset + slot + Table::index;
}
#endif
