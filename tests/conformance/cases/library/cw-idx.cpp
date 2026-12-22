/* cf-test
purpose = "A runtime integer index selects a character by reference"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return std::cw<"*">[0]; }
