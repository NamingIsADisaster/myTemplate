#pragma once
typedef int Rank;
#define DEFAULT_CAPACITY 3
// 当T为int时才可使用该归并排序
// #include"\cppProgram\myTemplate\myTemplate\Sort\mergeSort.h";

template<typename T> class myVector{
private: 
	Rank _size;
	int _capacity;
	T* _elem;

public:
	// 构造 & 析构
	myVector( ) :_size( 0 ), _capacity( DEFAULT_CAPACITY ), _elem( new T[DEFAULT_CAPACITY] ){ }

	// 拷贝构造，以及赋值的重载是必须的，因为可能要往函数里面传参数。
	myVector( const myVector<T>& v ) : _size(v._size), _capacity( v._capacity), _elem(new T[v._capacity] ){
		for( int i = 0; i < _size; i++ )
			_elem[i] = v._elem[i];
	}
	~myVector( ){
		delete [] _elem;
	}

	// 扩容
	void expand( ){
		if( _size < _capacity ) return;
		T *oldElem = _elem;
		_capacity <<= 1;
		_elem = new T[ _capacity ];
		for( int i = 0; i < _size; i++ )
			_elem[i] = oldElem[i];
		delete [] oldElem;
	}

	// 当前元素个数
	int size( ) const{
		return _size;
	}

	// 判空
	bool isEmpty( ) const{
		return !_size;
	}

	// 重载下标 '[]' 操作符
	T& operator[]( Rank _index ){
		return _elem[_index];
	}

	// 重载赋值 '=' 操作符
	myVector& operator= ( const myVector<T>& v ){
		if( this == &v ) return *this;
		
		T* oldElem = _elem;
		_elem = new T[v._capacity];
		_size = v._size;
		_capacity = v._capacity;

		for( int i = 0; i < v._size; ++i )
			_elem[i] = v._elem[i];
		
		delete[ ] oldElem;
		return *this;
	}

	// 插入，别忘了最后 _size++ !
	void insert( Rank r, T e ){
		expand();
		for( Rank i = _size; i > r; i-- )
			_elem[i] = _elem[i-1];
		_elem[r] = e, _size++;
	}

	// 删除，先是区间 [lo, hi) 删除，再是单个删除; 注意区间中更新_size的方式!
	int remove( Rank lo, Rank hi ){
		if( lo >= hi ) return -1;
		while( hi < _size )
			_elem[lo++] = _elem[hi++];
		_size = lo;
		return hi - lo;
	}
	T remove( Rank r ){
		T res = _elem[r];
		remove( r, r+1 );
		return res;
	}
};