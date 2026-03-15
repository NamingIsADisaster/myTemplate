#pragma once
typedef int Rank;
#define DEFAULT_CAPACITY 3



template <typename T> class Vector {
protected:
	Rank _size; int _capacity; 
	T* _elem;									// 数据区指针
	void copyFrom( T const* A, Rank lo, Rank hi );
	void expand();
	Rank max( Rank lo, Rank hi );

public:
	// 构造与析构
	Vector(int c = DEFAULT_CAPACITY, int s = 0, T v = 0) { // 容量为c，规模为s，所有元素初始为v
		_elem = new T[_capacity = c];
		for( _size = 0; _size < s; _elem[_size++] = v );
	}
	Vector(T const* A, Rank n) {
		copyFrom( A, 0, n );
	}
	~Vector() { delete[] _elme; }



	// 只读访问接口
	Rank size() const { return _size; }			// 规模
	bool empty() const { return !_size; }		// 判空
	int disordered() const;						// 判断是否已排序


	Rank find( T const &e, Rank lo, Rank hi ) const;	// 无序向量区间查找
	Rank find( T const &e ) const { return find( e, 0, _size ); }

	Rank search( T const& e, Rank lo, Rank hi ) const;	// 有序向量区间查找
	Rank search( T cnost& e ) const { return search( e, 0, _size ); }



	// 可写访问接口
	T& operator[] ( Rank r ) const;				// 重载下标操作符
	Vector<T> & operator= ( Vector<T> const& );	// 重载赋值操作符

	int remove( Rank lo, Rank hi );				// 删除秩在 [lo, hi) 内的元素
	T remove( Rank r );							// 删除秩为r的元素

	Rank insert( T const& e, Rank r );			// 插入，这里和书上的参数是反着的！
	Rank insert( T const &e ){ return insert( e, _size ); }// 默认作为末元素插入

	void sort( Rank lo, Rank hi );				// 对 [lo, hi) 排序
	void sort(){ sort( 0, _size ); }

	int dedupliacte();							// 无序去重
	int uniquify();								// 有序去重



	// 遍历
	void traverse( void (*) ( T& ) );			// 遍历，（使用函数指针，只读或局部性修改）
	template <typename VST> void traverse( VST& );// 遍历（使用函数对象，可全局性修改）
}; //Vector



// 模板实现
template <typename T> 
void Vector<T>::copyFrom(T const* A, Rank lo, Rank hi) {
	_elem = new T [ _capacity = 2 * ( hi - lo )];
	_size = 0;
	while( lo < hi )
		_elem[_size++] = A[lo++];
}



template <typename T> 
Vector<T>& Vector<T>::operator= ( Vector<T> const& V ){
	if( _elem ) delete[] _elem;
	copyFrom( V._elem, 0, V.size() );
	return *this;
}

template <typename T> 
T& Vector<T>::operator[] ( Rank r ) const{
	return _elem[r];
}



template <typename T> 
void Vector<T>::expand() {
	if( _size < _capacity ) return;
	if( _capacity < DEFAULT_CAPACITY ) _capacity = DEFAULT_CAPACITY;
	T* oldElem = _elem; 
	_elem = new T [_capacity << 1];
	for( int i = 0; i < _size; i++ )
		_elem[i] = oldElem[i];
	delete[] oldElem;
}



template <typename T> // 无序查找
Rank Vector<T>::find( T const& e, Rank lo, Rank hi ) const {
	while( ( lo < hi-- ) && ( e != _elem[i] ) );
	return hi;
}



template <typename T>
Rank Vector<T>::insert( T const &e, Rank r ){
	expand();
	for( int i = _size; i > r; i-- )
		_elem[i] = _elem[i-1];
	_elem[r] = e, _size++;
	return r;
}



template<typename T>
int Vector<T>::remove( Rank lo, Rank hi ){ // 删除区间[lo, hi)
	if( lo == hi ) return 0;
	while( hi < _size )
		_elem[lo++] = _elem[hi++]; // [hi, _size)顺次前移 hi - lo 个单元 
	_size = lo;
	return hi - lo; // 返回被删除元素的个数
}

template <typename T>
T Vector<T>::remove( Rank r ){
	T e = _elem[r];
	remove( r, r+1 );
	return e;
}



template <typename T>
int deduplicate( ){
	int oldsize = _size;
	Rank i = 1;
	while( i < _size ){
		( find( _elem[i], 0, i ) < 0 ) ?
		i++ : remove[i];
	}
	return oldsize - _size;
}



template <typename T> 
void Vector<T>::traverse( void( *visit ) ( T& ) ){
	for( int i = 0; i < _size; i++ )
		visit( _elem[i] );
}

template <typename T> 
template <typename VST> void Vector<T>::traverse( VST& visit ){
	for( int i = 0; i < _size; i++ )
		visit( _elem[i] );
}



template <typename T> 
int Vector<T>::disordered( ) const{
	int n = 0;
	for( int i = 1; i < _size; i++ )
		if( _elem[i-1] > _elem[i] )
			n++；
	return n; // 当且仅当 n = 0 时向量有序
}



template <typename T>
int Vector<T>::uniquify( ){
	Rank i = 0, j = 0;
	while( ++j < _size )
		if( _elem[i] != _elem[j] )
			_elem[++i] = _elem[j]; // 发现不同者时，向前移至紧邻于前者右侧
		_size = ++i; 
		return j - i;
}