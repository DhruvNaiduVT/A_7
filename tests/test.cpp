#define CATCH_CONFIG_MAIN
#include <iostream>
#include "catch2/catch.hpp"
#include "array/vector.hpp"

using dsac::array::Vector;

TEST_CASE("Test default Vector constructor "){

    Vector<int> test;

    REQUIRE(test.capacity()==0);
    REQUIRE(test.size()==0);
    REQUIRE(test.empty()==true);
};

TEST_CASE("Test push back function and reserve function and insert function  "){

    Vector<int> test;

    test.push_back(1);
    test.push_back(2);
    REQUIRE(test.capacity()==2);
    test.push_back(3);
    REQUIRE(test.capacity()==4);   
    test.insert(1,0);
    REQUIRE(test[0]==1);
    test.insert(2,2);
    REQUIRE(test.capacity()==8);
};

TEST_CASE("Test erase function and shrink function"){

    Vector<int> test;

    test.push_back(1);
    test.push_back(2);
    test.push_back(3);
    test.push_back(4);
    test.push_back(5);
    test.push_back(6);
    //sz = 6 cap = 8 
    test.erase(0);
    REQUIRE(test[0]!=1);
    REQUIRE(test.capacity() == 8);
    test.erase(0);
    test.erase(0);
    test.erase(0);
    REQUIRE(test.capacity() == 4);
    test.erase(0);
    test.erase(0);
    REQUIRE(test.capacity() == 1);



};

TEST_CASE("Test back and front functions"){

    Vector<int> test;
    

    test.push_back(1);
    test.push_back(2);
    test.push_back(3);
    test.push_back(4);
    test.push_back(5);
    test.push_back(6);
    //sz = 6 cap = 8 
    REQUIRE(test.front() == 1);
    REQUIRE(test.back() == 6);

};

TEST_CASE("Test pop back function"){

    Vector<int> test;
    

    test.push_back(1);
    test.push_back(2);
    test.push_back(3);
    test.push_back(4);
    test.push_back(5);
    test.push_back(6);
    //sz = 6 cap = 8 

    test.pop_back();
    REQUIRE(test.size() == 5);
    REQUIRE(test.capacity() == 8);
    test.pop_back();
    test.pop_back();
    test.pop_back();
    REQUIRE(test.size() == 2);
    REQUIRE(test.capacity() == 4);

};

TEST_CASE("Test shrink to fit function"){

    Vector<int> test;
    

    test.push_back(1);
    test.push_back(2);
    test.push_back(3);
    test.push_back(4);
    test.push_back(5);
    test.push_back(6);
    //sz = 6 cap = 8 

    test.shrink_to_fit();
    REQUIRE(test.capacity()==6);

    test.pop_back();
    test.pop_back();
    test.pop_back();
    test.pop_back();
    test.pop_back();
    test.pop_back();

    test.shrink_to_fit();
    REQUIRE(test.capacity()==1);


};