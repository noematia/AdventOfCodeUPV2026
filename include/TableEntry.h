#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

// Key and data pair of data type V used for Hash table
template <typename V> 
class TableEntry {
    public:
		std::string key;   // string of key that leads to data
		V value;           // data stored in slot of hash table
		
		//@brief Default constructor, creates empty node and key defaults to empty string
		TableEntry(){
			this->key = "";
		}

		/*@brief Constructs empty pair with named key
		  @param key key in TableEntry object*/ 
		TableEntry(std::string key){
			this->key = key;
		}

		/*@brief Constructs  key/data pair for HashTable
		  @param key key in object
		  @param value data stored in object*/
		TableEntry(std::string key, V value){
			this->key = key;
			this->value = value;
		}

		//@brief overload of == operator that compares keys, returns true if strings are equal
		friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2){
			return (te1.key == te2.key);
		}

		//@brief overload of != operator that compares keys, returns true if strings are different
		friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2){
			return !(te1.key == te2.key);
		}

		//@brief overload of << operator that allows to print pair
		friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te){
			out << "'" << te.key << "' => " << te.value;
			return out;
		}
    
};

#endif
