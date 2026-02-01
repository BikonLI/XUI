#include <iostream>

class A
{
public:
	A();
	~A();

private:
	int a;
};

A::A()
{
	std::cout << "A 构造函数" << std::endl;
	a = 100;
}

A::~A()
{
	std::cout << "A 析构函数" << std::endl;
}

class B
{
public:
	B();
	~B();

public:
	int b;
};

B::B()
{
	std::cout << "B 构造函数" << std::endl;
	b = 200;
}

B::~B()
{
	std::cout << "B 析构函数" << std::endl;
}

class C : public A, public B
{
public:
	C();
	~C();

private:
	int c;
};

C::C()
{
	std::cout << "C 构造函数" << std::endl;
	c = 300;
}

C::~C()
{
	std::cout << "C 析构函数" << std::endl;
}

class D {
public:
	int d;
	int d1;
	int d2;
};

extern "C" {
	int main() {
		C* c = new C;
		A* a = (A*)(c);
		B* b = dynamic_cast<B*>(c);

		D* d = (D*)(c);
		void* e = (void*)(c);
		B* f = (B*)(e);

		D* g = (D*)(c);

		std::cout << (int)(c) << std::endl;
		std::cout << (int)(a) << std::endl;
		std::cout << (int)(b) << std::endl;
		std::cout << (int)(d) << std::endl;
		std::cout << (int)(e) << std::endl;
		std::cout << (int)(f) << std::endl;
		std::cout << (int)(g) << std::endl;

		std::cout << b->b << std::endl;
		std::cout << f->b << std::endl;

		std::cout << g->d << std::endl;
		std::cout << g->d1 << std::endl;
		std::cout << g->d2 << std::endl;

		//int i = 0;
	}
}
