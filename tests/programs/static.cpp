#include <array>
#include <string_view>

constexpr std::string_view greeting = "hello cfcpp";
constexpr auto name = greeting.substr(6);
constexpr std::array<int, 4> values{10, 20, 30, 42};
constexpr const int* end = values.data() + values.size();
constexpr const int& lifetime = 42;
static_assert(lifetime == 42);
constexpr const int& answer = values[3];
struct View {
    const int* p;
    unsigned count;
    constexpr View(const int* a, const int* b) : p(a), count(b - a) {}
    constexpr int get(int i) const { return p[i]; }
};
constexpr View view(values.begin() + 1, values.end());
static_assert(name.size() == 5 && name[2] == 'c');
static_assert(*(end - 1) == answer && answer == 42);
static_assert(view.count == 3 && view.get(1) == 30);
constinit int result = view.get(2);
int main() {
    if (name[3] != 'p' || *view.p != 20 || end - values.begin() != 4) return 1;
    return result;
}
