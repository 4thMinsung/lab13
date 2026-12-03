#include "date.h"
#include <memory>
#include <vector>
// 4. main.cpp: 테스트

int main()
{
using namespace KwonMinSung2693018;

// -slicing problem
// date 객체를 원하는 값으로 초기화하여 선언한 후 print함수 호출
// dayOfYear 객체를 date 객체로 초기화하여 선언한 후 print함수 호출
    date d{2026, 12, 3}; d.print();
    dayOfYear c{d}; c.print(); //slicing problem발생!
    std::cout << std::endl;

// -slicing problem defeated (pointer)
// date 객체를 가리키는 포인터변수 선언한 후 print함수 호출
// dayOfYear을 가리키는 포인터변수를 선언, date 객체를 가리키는 포인터변수를 할당 후 print함수 호출
    date* dPtr{&d}; dPtr->print();
    dayOfYear* cPtr{dPtr}; cPtr->print();
    std::cout << std::endl;

// -slicing problem defeated (dynamic)
// dayOfYear을 가리키는 포인터변수를 선언, date으로 동적할당, print함수 호출, 동적할당 해제
    dayOfYear* bPtr = new date{2026, 11, 14}; bPtr->print();
    std::unique_ptr<dayOfYear> uPtr = std::make_unique<date>(2026, 12, 25); uPtr->print();
    std::cout << std::endl;

// -slicing problem defeated (smart pointer)
// 스마트포인터로도 테스트
// std::vector로도 테스트
    std::unique_ptr<dayOfYear> sPtr = std::make_unique<date>(2026, 12, 3); sPtr->print();
    std::cout << std::endl;

// dayOfYear 객체형 std::vector를 선언하고 첫번째에는 dayOfYear형, 두번째에는 date형을 넣어준 후 각각 print함수 호출
    std::vector<dayOfYear> v;
    v.push_back(c);
    v.push_back(d); // slicing problem 발생!
    for(const auto& vi : v) vi.print();    //v[0].print(); v[1].print();
    std::cout << std::endl;
 
// 포인터변수, 동적할당
    std::vector<dayOfYear*> vp;
    vp.push_back(dPtr);
    vp.push_back(cPtr);
    vp.push_back(bPtr);
    for(const auto& vi : vp) vi->print(); 
    std::cout << std::endl;
    
// 스마트포인터
    std::vector<std::unique_ptr<dayOfYear>> vs;
    vs.push_back(std::move(uPtr));
    vs.push_back(std::make_unique<dayOfYear>(12,3));
    for(const auto& vi : vs) vi->print(); 

    delete bPtr;

    return 0;
}