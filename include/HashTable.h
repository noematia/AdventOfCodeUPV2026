#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <vector>
#include "TableEntry.h"

#include "ListLinked.h"

template <typename V>
class HashTable{

    private:
        int n;
		int max;
		ListLinked<TableEntry<V>>* table;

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
        HashTable(int size){
			table = new ListLinked<TableEntry<V>>[size];
			n = 0;
			max = size;
		}

		~HashTable(){
			delete[] table;
		}
		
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

		V* search(std::string key){
			int pos = h(key);
			int pos2 = table[pos].search(TableEntry<V>(key));
			if(pos2 == -1){
				return nullptr;
			}
			return &table[pos][pos2].value;
		}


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

		int capacity(){
			return max;
		}

        int entries(){
			return n;
		}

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

		friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th){
			out << "Hash Table " << "(" << th.n << " entries, " << th.max << " max capacity):" << std::endl;
			for(int i = 0; i < th.max; i++){
				out << "Pos[" << i << "]:" << th.table[i] << std::endl;
			}
			out << "FIN" << std::endl;
			return out;
		}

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
