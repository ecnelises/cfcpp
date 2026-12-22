/* cf-test
purpose = "Bounded formatting reports the untruncated size and stops at the requested output count."
clauses = ["format.functions"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
int main() {
    char out[4] = {'?', '?', '?', '!'};
    auto r = std::format_to_n(out, 3, "x={:04}", 42);
    if (r.out != out + 3 || r.size != 6 || out[3] != '!') return 1;
    return out[0]=='x' && out[1]=='=' && out[2]=='0' && std::formatted_size("{:04}", 42)==4 ? 42 : 2;
}
