/* cf-test
purpose = "Array new constructs in ascending index order and array delete destroys in reverse order."
clauses = ["expr.new","expr.delete","class.dtor"]
mode = "run"
result = 42
hosted = true
*/
int count=0, log_value=0;
struct Cell {
    int id;
    Cell() : id(++count) {}
    ~Cell() { log_value=10*log_value+id; }
};
int main() {
    Cell* empty=new Cell[0];
    delete[] empty;
    auto data=new Cell[3];
    int first=data[0].id;
    delete[] data;
    return first==1 && log_value==321 ? 42 : 1;
}
