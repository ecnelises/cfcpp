/* cf-test
purpose = "Match the nested entity across translation units with different alias spellings."
clauses = ["temp.expl.spec", "basic.link"]
mode = "run"
result = 42
units = ["units/static-specialized-nested.cc"]
*/
template<class T> struct Box {
  struct Entry {
    static int n;
  };
};
using X = Box<char>;
using E = X::Entry;
template<> int X::Entry::n;
int *get();
int main() { return get() == &E::n ? X::Entry::n : 0; }
