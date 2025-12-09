#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict: public Dict<V> {

    private:
        // El árbol almacena objetos TableEntry<V>
        BSTree<TableEntry<V>>* tree;

    public:
        // Constructor: Crea el árbol vacío
        BSTreeDict() {
            tree = new BSTree<TableEntry<V>>();
        }

        // Destructor: Libera la memoria del árbol
        ~BSTreeDict() {
            delete tree;
        }

        // Métodos heredados de Dict<V> (Delegamos en el árbol)

        void insert(std::string key, V value) override {
            TableEntry<V> entry(key, value);
            tree->insert(entry);
        }

        V search(std::string key) override {
            TableEntry<V> query(key); // Creamos una entrada dummy solo con la clave
            // tree->search devuelve un TableEntry, extraemos su .value
            return tree->search(query).value;
        }

        V remove(std::string key) override {
            // Primero buscamos el valor para poder devolverlo
            V val = search(key);
            // Luego eliminamos la entrada del árbol
            TableEntry<V> query(key);
            tree->remove(query);
            return val;
        }

        int entries() override { // Nota: he quitado const porque Dict.h no lo suele tener en esta práctica
            return tree->size();
        }

        // Métodos propios de BSTreeDict

        V operator[](std::string key) {
             return search(key);
        }

        // Sobrecarga de impresión
        friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs){
            out << *(bs.tree); // Delegamos la impresión en el operator<< del árbol
            return out;
        }
};

#endif