/* cf-test
purpose = "Two threads can update distinct bit-field groups separated by a zero-width field."
clauses = ["intro.memory", "intro.races", "class.bit"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>
struct Record {
    unsigned a : 6;
    unsigned : 0;
    unsigned b : 6;
};
int main() {
    Record item{};
    std::thread worker([&] { item.a = 40; });
    item.b = 2;
    worker.join();
    return item.a + item.b;
}
