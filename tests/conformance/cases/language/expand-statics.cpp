/* cf-test
purpose = "Separate local statics across body instantiations"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
int main() {
  int n = 0;
  template for (int i = 0; int n1 : {1, 3, 5}) {
    static int visits = 0;
    n += ++visits + i++;
  }
  return n * 7;
}
