#include <iostream> 

class IntPtr 
{
    public: 
        int* ptr; 

        IntPtr() {ptr = NULL; } 
        IntPtr(int _n) : ptr(new int(_n)) {} 

        void move(IntPtr& other) 
        {
            this->ptr = other.ptr; 
            other.ptr = NULL; 
        } 

        ~IntPtr() 
        {
            if(ptr) 
                free(ptr); 
        } 
}; 

void test(void); 

int main(void) 
{
    test(); 
    return (0); 
} 

void test(void) 
{
    IntPtr p1(10); 
    IntPtr p2; 

    std::cout << "before move *p1 = " << *p1.ptr << std::endl; 
    std::cout << "before move *p2 = " << *p2.ptr << std::endl; 

    p1.move(p2); 

    std::cout << "after move *p1 = " << *p1.ptr << std::endl; 
    std::cout << "after move *p2 = " << *p2.ptr << std::endl; 
} 
