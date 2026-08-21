#pragma once
#define ListNodePosi(T) ListNode<T>*

template<typename T> class ListNode{
public:
	T data;
	ListNodePosi(T) pred, succ;

	// 构造
	ListNode<T>() : pred(nullptr), succ(nullptr){ }
	ListNode<T>( const T &t, ListNodePosi(T) p = nullptr, ListNodePosi(T) s = nullptr ) : data(t), pred(p), succ(s){ }
	// 析构
	~ListNode<T>( ){ }
	
	//ListNodePosi(T) insertAsPred( const ListNodePosi(T) t ){
	//	ListNodePosi( T ) newListNode = new ListNode<T>; // 一定注意这里创建节点时需要使用 NEW LISTNODE!
	//	newListNode->pred = t->pred, newListNode->succ = t;
	//	newListNode->pred->succ = newListNode;
	//	t->pred = newListNode;
	//	return newListNode;
	//}

	void insertAsSucc( ListNodePosi( T ) newListNode, ListNodePosi( T ) t ){
		newListNode->pred = t, newListNode->succ = t->succ;
		newListNode->succ->pred = newListNode;
		t->succ = newListNode;
	}

};
