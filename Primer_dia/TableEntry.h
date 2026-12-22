#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V>
class TableEntry {
    public:
        std::string key;
        V value;

        TableEntry() : key("") {}

        TableEntry(std::string key) {
            this->key = key;
        }

        TableEntry(std::string key, V value) {
            this->key = key;
            this->value = value;
        }

        friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key == te2.key;
        }

        friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return !(te1 == te2);
        }

        friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te) {
            out << te.key << " -> " << te.value;
            return out;
        }

	friend bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2) {
    return te1.key < te2.key;
}

friend bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2) {
    return te1.key > te2.key;
}
//opreadores aritmeticos directos
friend TableEntry<V> operator+(const TableEntry<V> &te, const V &val) {
    return TableEntry<V>(te.key, te.value + val);
}

friend TableEntry<V> operator-(const TableEntry<V> &te, const V &val) {
    return TableEntry<V>(te.key, te.value - val);
}

friend TableEntry<V> operator*(const TableEntry<V> &te, const V &val) {
    return TableEntry<V>(te.key, te.value * val);
}
};

#endif
