#pragma once
#include <cstdint>

namespace VM {

enum class ObjType {
    PAIR,
    FUNCTION,
    CLOSURE
};

struct Obj {
    ObjType type;
    bool marked;
    Obj* next;   // intrusive linked list for heap tracking

    Obj(ObjType t) : type(t), marked(false), next(nullptr) {}
};

struct ObjPair : Obj {
    Obj* left;
    Obj* right;
    ObjPair(Obj* l, Obj* r)
        : Obj(ObjType::PAIR), left(l), right(r) {}
};

struct ObjFunction : Obj {
    ObjFunction() : Obj(ObjType::FUNCTION) {}
};

struct ObjClosure : Obj {
    ObjFunction* fn;
    Obj* env;
    ObjClosure(ObjFunction* f, Obj* e)
        : Obj(ObjType::CLOSURE), fn(f), env(e) {}
};

}
