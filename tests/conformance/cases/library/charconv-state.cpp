/* cf-test
purpose = "C++26 conversion result objects test successful completion through explicit bool conversion."
clauses = ["charconv.syn"]
mode = "run"
result = 0
years = [26]
*/
#include <charconv>
int main() {
    char data[2]{};
    if (std::to_chars(data, data + 1, 99)) return 1;
    auto r = std::to_chars(data, data + 2, 99);
    int v = 0;
    return r && std::from_chars(data, r.ptr, v) && v == 99 ? 0 : 2;
}
