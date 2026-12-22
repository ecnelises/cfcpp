/* cf-test
purpose = "Temporaries are destroyed in reverse construction order at the end of the full-expression."
clauses = ["class.temporary","class.dtor"]
mode = "run"
result = 21
*/
int sequence;
struct Mark {
    int id;
    ~Mark() { sequence = sequence * 10 + id; }
};
int main() {
    (Mark{1}, Mark{2});
    return sequence;
}
