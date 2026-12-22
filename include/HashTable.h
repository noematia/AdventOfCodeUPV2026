#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <vector>
#include "TableEntry.h"

#include "ListLinked.h"

// @brief HashTable of variable type
template <typename V>
class HashTable{

    private:
        int n;                                // Number of Elements
		int max;                              // Number of slots
		ListLinked<TableEntry<V>>* table;     // Vector of Linked lists of pairs key/data. Each position on the vector is a slot on the Table

		/*@brief Hash function, evaluates string, takes into account order of letters
		  @param key input that turns into slot position
		  @returns slot id*/
		int h(std::string key){
			int x = 13;
			int s = 0;
			for(int i = key.size()-1; i >= 0; i--){
				s = s*x + (int)key[i];
				s %= this->max;
			}
			return s;
		}

    public:
		/*@brief HashTable object constructor
		  @param size number of slots in table*/
        HashTable(int size){
			table = new ListLinked<TableEntry<V>>[size];
			n = 0;
			max = size;
		}

		//@brief Table destructor
		~HashTable(){
			delete[] table;
		}
		
		/*@brief inserts data value into slot evaluated from key
		  @param key string that h(key) results in slot id for data
		  @param value data stored in slot
		  @note If a slot is already occupied, it prepends the new data into a linked list on that slot*/
		void insert(std::string key, V value){			
			V* found = search(key);
			if(found != nullptr){
				*found = value;
			} else {
				int pos = h(key);
				table[pos].prepend(TableEntry<V>(key,value)); 
				n++;
			}
		}

		/*@brief searches for data based on given key
		  @param key key that the hash function evaluates into slot
		  @returns pointer to data on slot. nullptr if not found
		  @note returns a pointer to allow modification of a slot when using operator[],
		  		if there is more than one item on the slot, it also locates the data in the linked list*/
		V* search(std::string key){
			int pos = h(key);
			int pos2 = table[pos].search(TableEntry<V>(key));
			if(pos2 == -1){
				return nullptr;
			}
			return &table[pos][pos2].value;
		}

		/*@brief removes data paired to introduced key
		  @param key key pair that contains the data
		  @returns data removed
		  @throws runtime_error if key is not found in table*/
		V remove(std::string key){
			int pos = h(key);
			int pos2 = table[pos].search(TableEntry<V>(key));
			if(pos2 == -1){
				throw std::runtime_error("Not Removed: Key not found");
			}
			V out = table[pos][pos2].value;
			table[pos].remove(pos2);
			n--;
			return out;
		}

		//@returns number of slots
		int capacity(){
			return max;
		}

		//@returns number of elements
        int entries(){
			return n;
		}

		/*@brief searches and returns memory direction to data paired to key, allows direct modification of data
		  @param key key paired with data in table to be searched
		  @returns memory direction of data
		  @note if key is not found, fills slot with key/data pair with empty data*/
		V& operator[](std::string key){
			V* out = search(key);
			if(out != nullptr){
				return *out;
			}
			int pos = h(key);
			table[pos].prepend(TableEntry<V>(key, V{}));
			n++;
			return table[pos][0].value;
		}

		//@brief overload of << operator to allow for printing
		friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th){
			out << "Hash Table " << "(" << th.n << " entries, " << th.max << " max capacity):" << std::endl;
			for(int i = 0; i < th.max; i++){
				out << "Pos[" << i << "]:" << th.table[i] << std::endl;
			}
			out << "FIN" << std::endl;
			return out;
		}

		/*@brief Turns HashTable into a vector
		  @returns std::vector of TableEntry with all key/data pairs in Hash Table*/
		std::vector<TableEntry<V>> to_vector(){
			std::vector<TableEntry<V>> v;
			for(int i = 0; i < max; i++){
				for(int j = 0; j < table[i].size(); j++){
					v.push_back(table[i][j]);
				}
			}
			return v;
		}
};

#endif
