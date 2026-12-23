/*
 * Estructuras de datos de las practicas (P1 y P2):
 *   - Node<T>, List<T>, ListLinked<T>
 *   - Dict<V>, TableEntry<V>, HashTable<V>
 *
 * Reunidas en un unico .h para facilitar la entrega y compilacion.
 */

#ifndef DIA5_H
#define DIA5_H

#include <ostream>
#include <stdexcept>
#include <string>

// ==================== NODE ====================

template <typename T>
class Node {
    public:
        T data;
        Node<T>* next;

        Node(T data, Node<T>* next = nullptr) : data(data), next(next) {}

        friend std::ostream& operator<<(std::ostream& out, const Node<T>& node) {
            out << node.data;
            return out;
        }
};

// ==================== LIST ====================

template <typename T>
class List {
    public:
        virtual ~List() = default;
        virtual void insert(int pos, T e) = 0;
        virtual void append(T e) = 0;
        virtual void prepend(T e) = 0;
        virtual T remove(int pos) = 0;
        virtual T get(int pos) = 0;
        virtual int search(T e) = 0;
        virtual bool empty() = 0;
        virtual int size() = 0;
};

// ==================== LISTLINKED ====================

template <typename T>
class ListLinked : public List<T> {
    private:
        Node<T>* first;
        int n;

    public:
        ListLinked() : first(nullptr), n(0) {}

        ~ListLinked() override {
            Node<T>* aux = first;
            while (aux != nullptr) {
                Node<T>* sig = aux->next;
                delete aux;
                aux = sig;
            }
        }

        T operator[](int pos) {
            return get(pos);
        }

        friend std::ostream& operator<<(std::ostream& out, const ListLinked<T>& list) {
            out << "[";
            Node<T>* aux = list.first;
            while (aux != nullptr) {
                out << aux->data;
                if (aux->next != nullptr) {
                    out << ", ";
                }
                aux = aux->next;
            }
            out << "]";
            return out;
        }

        void insert(int pos, T e) override {
            if (pos < 0 || pos > n) {
                throw std::out_of_range("Posicion invalida!");
            }
            if (pos == 0) {
                first = new Node<T>(e, first);
            } else {
                Node<T>* prev = first;
                for (int i = 0; i < pos - 1; i++) {
                    prev = prev->next;
                }
                prev->next = new Node<T>(e, prev->next);
            }
            n++;
        }

        void append(T e) override {
            insert(n, e);
        }

        void prepend(T e) override {
            insert(0, e);
        }

        T remove(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posicion invalida!");
            }
            Node<T>* aux;
            if (pos == 0) {
                aux = first;
                first = first->next;
            } else {
                Node<T>* prev = first;
                for (int i = 0; i < pos - 1; i++) {
                    prev = prev->next;
                }
                aux = prev->next;
                prev->next = aux->next;
            }
            T data = aux->data;
            delete aux;
            n--;
            return data;
        }

        T get(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posicion invalida!");
            }
            Node<T>* aux = first;
            for (int i = 0; i < pos; i++) {
                aux = aux->next;
            }
            return aux->data;
        }

        int search(T e) override {
            Node<T>* aux = first;
            int pos = 0;
            while (aux != nullptr) {
                if (aux->data == e) {
                    return pos;
                }
                aux = aux->next;
                pos++;
            }
            return -1;
        }

        bool empty() override {
            return n == 0;
        }

        int size() override {
            return n;
        }
};

// ==================== DICT ====================

template <typename V>
class Dict {
    public:
        virtual ~Dict() = default;
        virtual void insert(std::string key, V value) = 0;
        virtual V search(std::string key) = 0;
        virtual V remove(std::string key) = 0;
        virtual int entries() = 0;
};

// ==================== TABLEENTRY ====================

template <typename V>
class TableEntry {
    public:
        std::string key;
        V value;

        TableEntry(std::string key, V value) : key(key), value(value) {}
        TableEntry(std::string key) : key(key), value() {}
        TableEntry() : key(""), value() {}

        friend bool operator==(const TableEntry<V>& te1, const TableEntry<V>& te2) {
            return te1.key == te2.key;
        }

        friend bool operator!=(const TableEntry<V>& te1, const TableEntry<V>& te2) {
            return te1.key != te2.key;
        }

        friend std::ostream& operator<<(std::ostream& out, const TableEntry<V>& te) {
            out << "('" << te.key << "' => " << te.value << ")";
            return out;
        }
};

// ==================== HASHTABLE ====================

template <typename V>
class HashTable : public Dict<V> {
    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;

        int h(std::string key) {
            int sum = 0;
            for (std::size_t i = 0; i < key.size(); i++) {
                sum += static_cast<unsigned char>(key.at(i));
            }
            return sum % max;
        }

    public:
        HashTable(int size) {
            table = new ListLinked<TableEntry<V>>[size];
            n = 0;
            max = size;
        }

        ~HashTable() override {
            delete[] table;
        }

        int capacity() {
            return max;
        }

        int entries() override {
            return n;
        }

        void insert(std::string key, V value) override {
            int pos = h(key);
            if (table[pos].search(TableEntry<V>(key)) != -1) {
                throw std::runtime_error("Key '" + key + "' already exists!");
            }
            table[pos].prepend(TableEntry<V>(key, value));
            n++;
        }

        V search(std::string key) override {
            int pos = h(key);
            int idx = table[pos].search(TableEntry<V>(key));
            if (idx == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            return table[pos].get(idx).value;
        }

        V remove(std::string key) override {
            int pos = h(key);
            int idx = table[pos].search(TableEntry<V>(key));
            if (idx == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            V val = table[pos].remove(idx).value;
            n--;
            return val;
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream& out, const HashTable<V>& th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
            out << "==============\n\n";
            for (int i = 0; i < th.max; i++) {
                out << "== Cubeta " << i << " ==\n\n";
                out << th.table[i] << "\n\n";
            }
            out << "==============\n";
            return out;
        }
};

#endif