#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include <vector>
#include "BSNode.h"

template <typename T>
class BSTree {
    private:
        int nelem;        // numero de elementos guardados en el arbol
        BSNode<T>* root;  // puntero a la raiz

        // Busca el elemento bajando por izquierda o derecha; si llega a null no esta
        BSNode<T>* search(BSNode<T>* n, T e) const {
            if (n == nullptr) {
                throw std::runtime_error("Elemento no encontrado");
            } else if (n->elem < e) {
                return search(n->right, e);
            } else if (n->elem > e) {
                return search(n->left, e);
            } else {
                return n;
            }
        }

        // Inserta un elemento nuevo; si ya existe lanza excepcion
        BSNode<T>* insert(BSNode<T>* n, T e) {
            if (n == nullptr) {
                return new BSNode<T>(e);
            } else if (n->elem == e) {
                throw std::runtime_error("Elemento duplicado");
            } else if (n->elem < e) {
                n->right = insert(n->right, e);
            } else {
                n->left = insert(n->left, e);
            }
            return n;
        }

        // Igual que insert, pero si el elemento ya esta simplemente no lo mete
        // (asi no hay que usar try/catch cuando dos ramas dan el mismo intervalo)
        BSNode<T>* insert_unique(BSNode<T>* n, T e, bool &insertado) {
            if (n == nullptr) {
                insertado = true;
                return new BSNode<T>(e);
            } else if (n->elem == e) {
                insertado = false;
                return n;
            } else if (n->elem < e) {
                n->right = insert_unique(n->right, e, insertado);
            } else {
                n->left = insert_unique(n->left, e, insertado);
            }
            return n;
        }

        // Recorrido inorden (izquierda, nodo, derecha) para imprimirlo ordenado
        void print_inorder(std::ostream &out, BSNode<T>* n) const {
            if (n != nullptr) {
                print_inorder(out, n->left);
                out << n->elem << " ";
                print_inorder(out, n->right);
            }
        }

        // Recorrido inorden que guarda los elementos ya ordenados en un vector
        void to_inorder(BSNode<T>* n, std::vector<T> &out) const {
            if (n != nullptr) {
                to_inorder(n->left, out);
                out.push_back(n->elem);
                to_inorder(n->right, out);
            }
        }

        // El maximo siempre esta lo mas a la derecha posible
        T max(BSNode<T>* n) const {
            if (n == nullptr) {
                throw std::runtime_error("Arbol vacio");
            } else if (n->right != nullptr) {
                return max(n->right);
            } else {
                return n->elem;
            }
        }

        // Quita el nodo mas a la derecha y sube su hijo izquierdo si tiene
        BSNode<T>* remove_max(BSNode<T>* n) {
            if (n->right == nullptr) {
                BSNode<T>* leftChild = n->left;
                delete n;
                return leftChild;
            } else {
                n->right = remove_max(n->right);
                return n;
            }
        }

        // Elimina el nodo con valor e reorganizando sus hijos
        BSNode<T>* remove(BSNode<T>* n, T e) {
            if (n == nullptr) {
                throw std::runtime_error("Elemento no encontrado");
            } else if (n->elem < e) {
                n->right = remove(n->right, e);
            } else if (n->elem > e) {
                n->left = remove(n->left, e);
            } else {
                if (n->left != nullptr && n->right != nullptr) {
                    // Con dos hijos: sustituimos por el mayor de la izquierda
                    n->elem = max(n->left);
                    n->left = remove_max(n->left);
                } else {
                    // Con uno o ningun hijo: enlazamos directamente con el que quede
                    BSNode<T>* child = (n->left != nullptr) ? n->left : n->right;
                    delete n;
                    return child;
                }
            }
            return n;
        }

        // Borra primero los hijos y luego el nodo para no perder memoria
        void delete_cascade(BSNode<T>* n) {
            if (n != nullptr) {
                delete_cascade(n->left);
                delete_cascade(n->right);
                delete n;
            }
        }

    public:
        BSTree() {
            nelem = 0;
            root = nullptr;
        }

        ~BSTree() {
            delete_cascade(root);
        }

        int size() const {
            return nelem;
        }

        T search(T e) const {
            return search(root, e)->elem;
        }

        T operator[](T e) const {
            return search(e);
        }

        void insert(T e) {
            root = insert(root, e);
            nelem++;
        }

        // Inserta sin repetir; solo suma 1 a nelem si de verdad se ha anadido
        void insertUnique(T e) {
            bool insertado = false;
            root = insert_unique(root, e, insertado);
            if (insertado) {
                nelem++;
            }
        }

        // Llena out con los elementos ordenados de menor a mayor
        void inorder(std::vector<T> &out) const {
            out.clear();
            out.reserve(nelem); // reserva el sitio justo de una vez
            to_inorder(root, out);
        }

        void remove(T e) {
            root = remove(root, e);
            nelem--;
        }

        friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst) {
            bst.print_inorder(out, bst.root);
            return out;
        }
};

#endif