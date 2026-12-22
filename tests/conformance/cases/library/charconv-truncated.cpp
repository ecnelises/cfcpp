/* cf-test
purpose = "An insufficient output range returns last and value_too_large without changing adjacent bytes."
clauses = ["charconv.to.chars"]
mode = "run"
result = 0
*/
#include <charconv>
int main() {
    char data[4] = {'!', 'x', 'x', '?'};
    auto r = std::to_chars(data + 1, data + 3, -10);
    return r.ec == std::errc::value_too_large && r.ptr == data + 3 && data[0] == '!' &&
           data[3] == '?' ? 0 : 1;
}
