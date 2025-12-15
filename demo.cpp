int* g_ptr = new int;

// Clang SA
int deref_null_pointer()
{
    int* p = nullptr;
    return *p;
}

// Clang SA
int deref_dangling_pointer()
{
    int* p = new int;
    *p = 0;
    delete p;
    return *p;
}

// Clang SA
int deref_wild_pointer()
{
    int* p;
    return *p;
}

int pointer_arithmetric_operation()
{
    int buffer[2] { 0 };
    int* p = buffer + 1;
    return *p;
}

// Clang SA
int* return_stack_variable() 
{
    int var { 0 };
    return &var;
}

int misaligned_addr()
{
    int buffer[2] { 0 };
    int* p = (int*) (((char*) buffer) + 1);
    return *p;
}

int shared_global_mutable_pointer(int* p)
{
    *p = 123;
    return *p;
}

int main(int argc, char* argv[])
{
    int sum { 0 };
    sum += deref_null_pointer();
    sum += deref_dangling_pointer();
    sum += deref_wild_pointer();
    sum += pointer_arithmetric_operation();
    sum += *return_stack_variable();
    sum += misaligned_addr();
    sum += shared_global_mutable_pointer(g_ptr);

    return sum;
}