#ifndef NODE_H
#define NODE_H

#include <iostream>

//Linked List Node of data type T
template<typename T>
class Node{
	public:
		T data;         //Data in node
		Node<T>* next;  //Pointer to next in list

		/*@brief Node Constructor
		  @param data data stored in node
		  @param next pointer to next in list, defaults to nullptr*/
		Node(T data, Node<T>* next = nullptr){
			this->data = data;
			this->next = next;
		}

		/*@brief overload of << operator that prints data in node*/
		friend std::ostream& operator<<(std::ostream &out, const Node<T> &node){
			out << node.data;
			return out;
		}
};

#endif
