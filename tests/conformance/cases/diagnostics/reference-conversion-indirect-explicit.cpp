/* cf-test
purpose = "Copy-initialization in the indirect binding step excludes explicit conversion templates even for a directly initialized reference."
clauses = ["dcl.init.ref", "temp.deduct.conv", "over.match.conv"]
mode = "diagnose"
code = "E.type.reference"
*/
#include <type_traits>
struct View {
  template<class T> requires std::is_same_v<T, int>
  explicit operator T &() const;
};
void test(View source) {
  const int &value(source); // cf-fail
}
