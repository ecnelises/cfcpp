/* cf-test
purpose = "Check conversion access in the lexical context of the indexing operation."
clauses = ["expr.prim.pack.index", "expr.const.const", "class.conv.fct"]
years = [26]
mode = "run"
result = 42
*/
class Index {
  constexpr operator unsigned() const { return 1; }

public:
  template<class... T> static constexpr auto elem(T... args) {
    return args...[Index{}];
  }
};
int main() { return Index::elem(1, 42); }
