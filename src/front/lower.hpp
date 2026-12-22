#pragma once
#include "front/ast.hpp"

namespace cf::front {
void emitTables(Context& ctx, ir::Module& module, bool eval);
void emitRTTI(Context& ctx, ir::Module& module, bool eval);
void emitExceptions(Context& ctx, ir::Module& module, bool eval);
ir::Op operation(const string& op);
struct Lower {
    Context& ctx;
    ir::Module& module;
    bool eval, checked;
    Function* source = nullptr;
    ir::Function& out;
    ir::Builder b;
    int resultAddress = 0, object = 0;
    std::unordered_map<Variable*, int> locals;
    std::unordered_map<Expr, int> bound;
    struct Lifetime {
        int address;
        Ty type;
        Expr origin = nullptr;
        bool conditional = false;
        int previousHandler = 0;
    };
    vector<Lifetime> live, temps;
    void endLifetime(Lifetime lifetime);
    void finishTemps(size_t keep = 0);
    void extend(Expr expr, size_t start);
    int fullExpression(Expr expr);
    struct Destination {
        int label;
        size_t keep;
    };
    vector<Destination> exits, next, handlers;
    vector<std::pair<int, Ty>> constructing;
    vector<int> partialExceptions;
    int initializingGuard = 0;
    int exceptionState();
    int exceptionOperation(Expr e);
    int atomicExpression(Expr e);
    void tryBlock(Expr e);
    void throwExpression(Expr e);
    void throwObject(Ty type, Expr operand, Loc loc);
    void throwStandard(string name, Loc loc);
    void propagate(int frame);
    void checkException();
    void endHandler(int frame, int previous);
    void releaseException(int frame);
    std::unordered_map<Expr, int> cases;
    Map<int> labels;
    std::unordered_set<string> defined;
    Lower(Context& c, ir::Module& m, bool evaluate = false)
        : ctx(c), module(m), eval(evaluate), checked(m.target.arch == Target::VM),
          out(m.functions.emplace_back()), b{out} {}
    void function(Function& f);
    void statement(Expr e);
    int value(Expr e);
    int place(Expr e);
    int variable(Variable* var);
    int cast(int v, ir::Type from, ir::Type to);
    int load(int p, Ty t);
    void store(int p, int v, Ty t);
    int offset(int p, int64_t n);
    int binary(Expr e);
    int select(Expr e, bool address, int destination = 0);
    int call(Expr e, int destination = 0);
    int external(const string& symbol, ir::Type t, vector<int> args);
    void init(int p, Ty type, Expr e);
    void destroy(int p, Ty type);
    void setDynamicType(int p, Record* r);
    int adjustPointer(int pointer, int64_t adjustment);
    int dynamicCast(Expr e);
    void cleanup(size_t keep);
    void declare(Variable* v);
    void global(Variable& v);
    void globals(const Vars& vars);
    void finalizer(Variable& v);
    void finalizeAll();
    void switchStatement(Expr e);
    void loop(Expr e);
    int allocate(Ty t);
    void guard(int reason, Loc loc);
    void checkSequencing(Expr a, Expr other, const Loc& loc);
};
} // namespace cf::front
