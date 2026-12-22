/* cf-test
purpose = "The exception object remains alive inside the handler and is destroyed as it exits."
clauses = ["except.throw","except.handle"]
mode = "run"
result = 42
*/
int live = 0;
struct Item {
    Item() { ++live; }
    Item(const Item&) { ++live; }
    ~Item() { --live; }
};
int main() {
    int during = 0;
    try { throw Item{}; } catch (const Item&) { during = live; }
    return during == 1 && live == 0 ? 42 : 1;
}
