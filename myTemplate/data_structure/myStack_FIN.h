#pragma once
#include"myVector_FIN.h"

template<typename T>class myStack{
private:
	myVector<T> _v;
public:
	// 判空
	bool isEmpty( ) const{
		return _v.isEmpty();
	}

	// 栈中元素个数
	int size( ) const{
		return _v.size( );
	}

	// push
	// void push( T& e ){ // ERROR! 此时如果试图 push(5) 就会发生错误!
	void push( const T& e ){ // 或 void push( T e )
		_v.insert( _v.size(), e );
	}

	// pop
	T pop( ){
		return _v.remove( _v.size()-1 );
	}

	// 查看栈顶; 注意，pop()的返回类型用T，top()的返回类型用 T&, 有利于修改栈顶元素:
	// stk.top() = some_value;
	// 但是对pop(), 如果试图以 T& 返回，会出现:
	// T &x = stk.pop(), 此时 x 是指向原先栈顶元素的引用，不安全! 
	T& top( ){
		return _v[_v.size()-1];
	}

};