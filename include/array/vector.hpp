#include <iostream>

#pragma once

#include <algorithm>  //for std::max

namespace dsac::array {

template <typename T>
class Vector {

private:
    int cap{0};
    int sz{0};
    T* data{nullptr};

public:
//functions taken from vector presentation from class
    //empty
    Vector() = default;
    
    //capacity
    int capacity() const{

        return cap;
    }

    //elements stored
    int size() const{
        return sz;
    }
    
    // True is empty
    bool empty() const{
        return sz == 0;
    }
    
    //element at index when vector is const
    const T& operator[](int i) const{
        return data[i];
    }
    
    //element at index when vector is non-const
    T& operator[](int i){
        return data[i];
    }
    
    // at function for const
    const T& at(int i) const{
        if(i<0||i>=sz){
            throw std::out_of_range("Invalid Index");
        }
        return data[i];
    }
    
    // at function for non const
    T& at(int i){

        if(i<0||i>=sz){
            throw std::out_of_range("Invalid Index");
        }
        return data[i];
    }
    
    // first element
    const T& front() const{
        return data[0];
    }

    // first element
    T& front(){
        return data[0];
    }
    
    // last element
    const T& back() const{
        return data[sz-1];
    }

    // last element
    T& back(){
        return data[sz-1];
    }
    
    // insert at end
    void push_back(const T& elem){
        if(sz == cap){
            reserve(std::max(1,2*cap));
        }
        data[sz++] = elem;  
    }

    // remove from end
    // also call shrink
    void pop_back(){

        if(sz == 0)
        {
            throw std::out_of_range("Size already 0");
        }
        sz--;
        shrink();
    }

    // insert at index
    void insert(int i, const T& elem){
        if(i<0||i>=sz){
            throw std::out_of_range("Invalid Index");
        }
        if(sz == cap){
            reserve(std::max(1,2*cap));
        }
        for(int k{sz-1};k>=i;k--)
        {
            data[k+1]=std::move(data[k]);
        }

        data[i] = elem;
        sz++;
    }

    // removes at index
    // also call shrink
    void erase(int i){
        if(i<0||i>=sz){
            throw std::out_of_range("Invalid Index");
        }
        for(int k{i+1};k<sz;k++){
            data[k-1] = std::move (data[k]);
        }
        sz--;
        shrink();
    }

    //capacity >= minimum
    void reserve(int minimum){
        if(cap<minimum){
            T* temp = new T[minimum];
            for(int k{0};k<sz;k++){
                temp[k] = std::move(data[k]);
            }
            delete[] data;
            data = temp;
            cap = minimum;
        }
    }

    // called by other functions to reduce cap by half 
    // when sz <= cap/4 
    void shrink(){
        int cap_new;
        if(sz<=cap/4){ //determines if capacity needs to be shrunk or not 

            if(cap<=3){
                cap_new = 1;
            }
            else{
            cap_new = cap/2;
            }
            
            T* temp = new T[cap_new];

            for(int k{0};k<sz;k++){
                temp[k] = data[k];
            }

            delete[] data;
            data = temp;
            cap = cap_new;
        }
    }
    
    // explicitly reduce the cap to sz and keep at least 1 slot
    void shrink_to_fit(){
     int cap_new;
            if(sz == 0){
                cap_new = 1;
            }
            else{
            cap_new = sz;
            }
            
            T* temp = new T[cap_new];

            for(int k{0};k<sz;k++){
                temp[k] = data[k];
            }

            delete[] data;
            data = temp;
            cap = cap_new;
    }
    


}; //end class Vector
}//end namespace dsa