/* cf-test
purpose = "An exception during array initialization destroys only the successfully constructed prefix in reverse order."
clauses = ["expr.new","except.ctor"]
mode = "run"
result = 42
hosted = true
*/
int count=0, log_value=0;
struct Cell {
    int id;
    Cell() : id(++count) { if (id==3) throw id; }
    ~Cell() { log_value=10*log_value+id; }
};
int main() {
    try {
        auto cells=new Cell[4];
        delete[] cells;
    } catch(int failed) {
        if(failed==3 && count==3 && log_value==21) return 42;
    }
    return 1;
}
