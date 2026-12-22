/* cf-test
purpose = "An explicit list initializes the prefix of a dynamic array and the remaining elements are value-initialized."
clauses = ["expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
int main() {
    int n=4;
    auto p=new int[n]{3,16,23};
    auto q=new int[]{2,4};
    int result=p[0]+p[1]+p[2]+p[3]+q[1]-2*q[0];
    delete[] q;
    delete[] p;
    return result;
}
