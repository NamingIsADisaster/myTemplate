#pragma once
#include"listnode.h"

template<typename T> class List{
private:
	int _size; 
	ListNodePosi(T) header, trailer;

protected:
	void init();
	int clear();
	void copyNodes( ListNodePosi(T), int );

public:
	List(){}
	~List();

	// 只读访问接口
	Rank size() const { return _size; }
	bool empty() const{ return _size <= 0; }
	T& operator[] ( Rank r ) const;



};

template<typename T> 
void List<T>::init( ){
	header = new ListNode<T>, trailer = new ListNode<T>;
	header->succ = trailer, header->pred = NULL;
	trailer->pred = header, trailer->succ = NULL;
	_size = 0;
}