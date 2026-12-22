#ifndef LIST_LINKED_H
#define LIST_LINKED_H

#include <ostream>
#include <stdexcept>
#include "Node.h"

//@brief Linked List of nodes with data type T
template <typename T>
class ListLinked{

    private:
		
		Node<T>* first;   //pointer to first position in List
		int n;            //number of elements in List

    public:

		//@brief default constructor of empty list
        ListLinked(){
			first = nullptr;
			n = 0;
		}

		/*@brief inserts Node in a specific position
		  @param pos position in list
		  @param e data of node
		  @throws out_of_range if a position <0 or >size(), extending the list*/
		void insert(int pos, T e){
			if(pos < 0 || pos > n){
				throw std::out_of_range("Position out of range of List");
			}
			if(pos == 0){
				Node<T>* node = new Node<T>(e,first);
				first = node;
			} else {
				Node<T>* node = new Node<T>(e);
				Node<T>* aux = first;
				Node<T>* prev = nullptr;
				for(int i = 0; i < pos; i++){
					prev = aux;
					aux = aux->next;
				}
				node->next = aux;
				prev->next = node;
			}
			this->n++;
		}

		/*@brief appends node to list
		  @param e data of node to append*/
		void append(T e){
			insert(n, e);
		}

		/*@brief prepends node to list
		  @param e data of node to prepend*/
		void prepend(T e){
			insert(0, e);
		}

		/*@brief removes node in a given position
		  @param pos position to remove
		  @returns data in node removed
		  @throws out_of_range if given position <0 or >=size()*/
		T remove(int pos){
			T node;
			if(pos < 0 || pos >= n){
				throw std::out_of_range("Position out of range of List");
			}
			if(pos == 0){
				node = first->data;
				Node<T>* aux = first;
				first = first->next;
				delete aux;
			} else {
				Node<T>* aux = first;
				Node<T>* prev = nullptr;
				for(int i = 0; i < pos; i++){
					prev = aux;
					aux = aux->next;
				}
				node = aux->data;
				prev->next = aux->next;
				delete aux;
			}
			this->n--;
			return node;
		}

		/*@brief gets data in a given position
		  @param pos position to fetch
		  @returns memory direction to data in list, allows modification
		  @throws out_of_range if given position <0 or >=size()*/
		T& get(int pos){
			if(pos < 0 || pos >= n){
				throw std::out_of_range("Position out of range of List");
			}
			Node<T>* aux = first;
			for(int i = 0; i < pos; i++){
				aux = aux->next;
			}
			return aux->data;
		}

		/*@brief searches for position of data in list
		  @param e data to search
		  @returns integer of position in list. -1 if not found*/
		int search(T e){
			if(empty()){
				return -1;
			}
			int pos = 0;
			Node<T>* aux = first;
			while(aux->next != nullptr && aux->data != e){
				aux = aux->next;
				pos++;
			}
			return aux->data == e ? pos : -1;
		}

		//@returns boolean if list is empty
		bool empty(){
			return first == nullptr? true : false;
		}

		//@returns size of list
		int size(){
			return n;
		}

		/*@brief searches for data in position, allows modification
		  @param position to search
		  @returns memory direction to position in list*/
		T& operator[](int pos){
			return get(pos);
		}

		//@brief overload of << operator to print list
		friend std::ostream& operator<<(std::ostream &out, ListLinked &list){
			out << "List => [";
			if(!list.empty()){
				Node<T>* aux = list.first;
				while(aux->next!= nullptr){
					out << aux->data << ", ";
					aux = aux->next;
				}
				out << aux->data;
			}
			out << "]";
			return out;
		}

		//List destructor
		~ListLinked(){
			if(!empty()){
				Node<T>* aux = first;
				while(first!=nullptr){
					aux = first->next;
					delete first;
					first = aux;
				}
			}
		}
};

#endif
