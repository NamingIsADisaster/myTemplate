#pragma once
typedef int Rank;
#define ListNodePosi(T) ListNode<T>*

// 双向链表实现的列(链)表节点
template<typename T> struct ListNode{
// 成员
	T data;
	ListNodePosi(T) pred, succ;
// 构造函数
	ListNode(){} // 针对header和trailer的构造
	ListNode( T e, ListNodePosi(T) p = NULL, ListNodePosi(T) s = NULL )
		: data(e), pred(p), succ(s){}
// 操作接口
	ListNodePosi(T) insertAsPred( T const& e );
	ListNodePosi(T) insertAsSucc( T const& e );
};