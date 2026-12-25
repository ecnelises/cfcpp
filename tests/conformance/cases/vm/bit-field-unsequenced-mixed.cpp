/* cf-test
purpose = "A change of underlying type and a nonzero unnamed bit-field leave adjacent fields in one memory location."
clauses = ["intro.memory", "intro.execution", "class.bit"]
mode = "vm-ub"
code = "E.vm.ub.unsequenced"
*/
struct Record {
    unsigned char a : 6;
    unsigned : 3;
    unsigned b : 6;
};
int main() {
    Record data{40, 2};
    return data.a++ + data.b; // cf-fail
}
