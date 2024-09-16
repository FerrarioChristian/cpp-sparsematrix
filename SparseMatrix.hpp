/**
 * @file SparseMatrix.hpp
 *
 * @brief File di dichiarazioni/definizioni della classe SparseMatrix templata
 */

#ifndef SPARSEMATRIX_HPP
#define SPARSEMATRIX_HPP

#include <cassert>
#include <iostream>

/**
 * @brief classe SparseMatrix
 *
 * La classe implementa una matrice sparsa di elementi di tipo T.
 * Solo gli elementi diversi da un valore di default D (di tipo T) vengono memorizzati.
 * La valutazione di uguaglianza è realizzata tramite il funtore Equal.
 */

template <typename T, typename Equals>
class SparseMatrix {

private:
    /**
     * @brief struttura Element
     *
     * Struttura dati elemento interno che viene usata per popolare la matrice.
     */
    struct Element {
        const int row; ///< Indice di riga
        const int col; ///< Indice di colonna
        T value;       ///< Valore dell'elemento
        Element *next; ///< Puntatore all'elemento successivo

        /**
         * @brief Costruttore di default
         *
         * Inizializza un elemento con indici a 0 e valore di default.
         * Essendo un costruttore di una struct privata può essere chiamato solo dalla classe SparseMatrix.
         * In questo caso non è mai utilizzato, quindi l'implementazione è irrilevante ma è utile averlo
         * a disposizione per un possibile utilizzo futuro.
         *
         * @post row == 0
         * @post col == 0
         * @post value == D
         * @post next == nullptr
         */
        Element() : row(0), col(0), value(T()), next(nullptr) {}

        /**
         * @brief Costruttore parametrico
         *
         * Inizializza un elemento con il valore e gli indici specificati.
         *
         * @param r Indice di riga.
         * @param c Indice di colonna.
         * @param v Valore da memorizzare nell'elemento.
         * @param n Puntatore all'elemento successivo.
         */
        Element(const int r, const int c, const T &v, Element *n) : row(r), col(c), value(v), next(n) {}

        /**
         * @brief Copy constructor
         *
         * Costruisce un nuovo elemento come copia di un altro elemento.
         *
         * @param other Elemento da copiare
         */
        Element(const Element &other) : row(other.row), col(other.col), value(other.value), next(nullptr) {}
    };

    int rows;        ///< Numero di righe della matrice
    int cols;        ///< Numero di colonne della matrice
    T default_value; ///< Valore di default degli elementi della matrice
    Element *head;   ///< Puntatore alla testa della lista di elementi
    Equals equals;   ///< Funtore di uguaglianza

    /**
     * @brief Trova l'elemento con gli indici specificati.
     *
     * @param r Indice di riga.
     * @param c Indice di colonna.
     * @return Puntatore all'elemento se trovato, nullptr altrimenti.
     */
    Element *find(int r, int c) const {
        Element *current = head;
        while (current != nullptr) {
            if (current->row == r && current->col == c) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    /**
     * @brief Rimuove l'elemento in posizione (i,j)
     *
     * @param i
     * @param j
     */
    void remove(const int i, const int j) {
        Element *current = head;
        Element *previous = nullptr;

        while (current != nullptr) {
            if (current->row == i && current->col == j) {
                if (previous == nullptr) {
                    head = current->next;
                } else {
                    previous->next = current->next;
                }
                delete current;
                return;
            }
            previous = current;
            current = current->next;
        }
    }

public:
    /**
     * @brief Costruttore di default
     *
     * Inizializza una matrice sparsa vuota e di dimensione 1x1.
     *
     * @post head == nullptr
     */
    SparseMatrix() : rows(1), cols(1), default_value(T()), head(nullptr) {}

    /**
     * @brief Costruttore parametrico
     *
     * Inizializza una matrice sparsa di dimensione r x c con valore di default default_val.
     *
     * @param r Numero di righe.
     * @param c Numero di colonne.
     * @param default_val Valore di default degli elementi.
     */
    SparseMatrix(int r, int c, const T &default_val)
        : rows(r), cols(c), default_value(default_val), head(nullptr), equals() {
        assert(rows > 0 && cols > 0);
    }

    /**
     * @brief Copy constructor
     *
     * Costruisce una nuova matrice sparsa come copia di un'altra matrice sparsa.
     *
     * @param sm Matrice sparsa da copiare
     * @throw std::bad_alloc possibile eccezione di allocazione
     */
    SparseMatrix(const SparseMatrix &sm) : rows(sm.rows), cols(sm.cols), default_value(sm.default_value), head(nullptr), equals(sm.equals) {
        try {
            Element *current = sm.head;
            Element *prev = nullptr;
            while (current != nullptr) {
                Element *element = new Element(*current);
                if (prev == nullptr) {
                    head = element;
                } else {
                    prev->next = element;
                }
                prev = element;
                current = current->next;
            }
        } catch (...) {
            clear();
            throw;
        }
    }

    /**
     * @brief Distruttore
     *
     * Dealloca tutta la memoria occupata dalla matrice sparsa.
     *
     * @post tutti gli elementi della matrice sono stati deallocati, head = nullptr
     */
    ~SparseMatrix() {
        clear();
    }

    /**
     * @brief Operatore di assegnamento
     *
     * Assegna una matrice sparsa ad un'altra.
     *
     * @param sm SparseMatrix da copiare
     * @return reference alla matrice sparsa this
     * @throw std::bad_alloc possibile eccezione di allocazione
     */
    SparseMatrix &operator=(const SparseMatrix &sm) {
        try {
            if (this != &sm) {
                SparseMatrix tmp(sm);
                std::swap(head, tmp.head);
                std::swap(rows, tmp.rows);
                std::swap(cols, tmp.cols);
                std::swap(default_value, tmp.default_value);
                std::swap(equals, tmp.equals);
            }
        } catch (...) {
            clear();
            throw;
        }
        return *this;
    }

    /**
     * @brief Restituisce il numero di righe della matrice
     *
     * @return Il numero di righe della matrice
     */
    int getRows() const {
        return rows;
    }

    /**
     *
     * @brief Restituisce il numero di colonne della matrice
     *
     * @return Il numero di colonne della matrice
     */
    int getCols() const {
        return cols;
    }

    /**
     * @brief Restituisce il valore di default della matrice
     *
     * @return Il valore di default della matrice
     */
    T getDefaultValue() const {
        return default_value;
    }

    /**
     * @brief Inserisce un elemento nella matrice alla posizione (i,j)
     *
     * @param i
     * @param j
     * @param value
     */
    void set(const int i, const int j, const T &value) {
        assert(i >= 0 && i < rows && j >= 0 && j < cols);

        Element *existing = find(i, j);

        if (existing != nullptr) {
            if (equals(value, default_value)) {
                remove(i, j);
            } else {
                existing->value = value;
            }
            return;
        } else if (!equals(value, default_value)) {
            Element *element = new Element(i, j, value, nullptr);

            if (head == nullptr || (head->row > i || (head->row == i && head->col > j))) {
                // inserimento in testa se la lista è vuota o se l'elemento da inserire viene prima degli attuali
                element->next = head;
                head = element;
            } else {
                Element *current = head;
                while (current->next != nullptr && (current->next->row < i || (current->next->row == i && current->next->col < j))) {
                    current = current->next;
                }
                element->next = current->next;
                current->next = element;
            }
        }
    }

    /**
     * @brief Restituisce una copia del valore dell'elemento in posizione (i,j)
     * Se l'elemento non è presente, restituisce il valore di default.
     *
     * @param i
     * @param j
     * @return const T&
     */
    const T& operator()(const int i, const int j) const {
        assert(i >= 0 && i < rows && j >= 0 && j < cols);

        Element *existing = find(i, j);
        if (existing != nullptr) {
            return existing->value;
        } else {
            return default_value;
        }
    }

    /**
     * @brief Restituisce il numero di elementi memorizzati nella matrice
     *
     * @return Il numero di elementi memorizzati nella matrice
     */
    int size() const {
        int count = 0;
        Element *current = head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }

    /**
     * @brief Cancella tutti gli elementi della matrice.
     *
     * @post La matrice è vuota.
     */
    void clear() {
        Element *current = head;
        while (current != nullptr) {
            Element *temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
    }

    /**
     * @brief Iteratore costante per la matrice sparsa.
     */
    class const_iterator {
    public:
        typedef std::forward_iterator_tag iterator_category;
        typedef Element value_type;
        typedef ptrdiff_t difference_type;
        typedef const Element *pointer;
        typedef const Element &reference;

        /**
         * @brief Costruttore di default.
         *
         * Inizializza un iteratore costante.
         */
        const_iterator() : current(nullptr) {}

        /**
         * @brief Costruttore parametrico.
         *
         * Inizializza un iteratore costante a partire dall'elemento passato.
         *
         * @param start Puntatore all'elemento da cui iniziare l'iterazione.
         */
        const_iterator(Element *start) : current(start) {}

        /**
         * @brief Costruttore di copia.
         *
         * Inizializza un iteratore costante copiandone un altro.
         *
         * @param other L'iteratore da copiare.
         */
        const_iterator(const const_iterator &other) : current(other.current) {}

        /**
         * @brief Distruttore dell'iteratore.
         */
        ~const_iterator() {}

        /**
         * @brief Operatore di assegnamento.
         *
         * Assegna un iteratore costante a un altro.
         *
         * @param other L'iteratore da copiare.
         * @return Un riferimento all'iteratore assegnato.
         */
        const_iterator &operator=(const const_iterator &other) {
            current = other.current;
            return *this;
        }

        /**
         * @brief Operatore di pre-incremento.
         *
         * Avanza l'iteratore alla posizione successiva.
         *
         * @return Un riferimento all'iteratore avanzato.
         */
        const_iterator &operator++() {
            if (current != nullptr) {
                current = current->next;
            }
            return *this;
        }

        /**
         * @brief Operatore di post-incremento.
         *
         * Avanza l'iteratore alla posizione successiva.
         *
         * @return L'iteratore alla posizione precedente.
         */
        const_iterator operator++(int) {
            const_iterator tmp(*this);
            ++(*this);
            return tmp;
        }

        /**
         * @brief Dereferenzia l'iteratore.
         *
         * @return Il riferimento al valore puntato dall'iteratore.
         */
        reference operator*() const {
            return *current;
        }

        /**
         * @brief Accede al membro puntato dall'iteratore.
         *
         * @return Un puntatore al valore puntato dall'iteratore.
         */
        pointer operator->() const {
            return current;
        }

        /**
         * @brief Operatore di uguaglianza.
         *
         * Confronta due iteratori per uguaglianza.
         *
         * @param other L'iteratore da confrontare.
         * @return true se gli iteratori sono uguali, false altrimenti.
         */
        bool operator==(const const_iterator &other) const {
            return current == other.current;
        }

        /**
         * @brief Operatore di disuguaglianza.
         *
         * Confronta due iteratori per disuguaglianza.
         *
         * @param other L'iteratore da confrontare.
         * @return true se gli iteratori sono diversi, false altrimenti.
         */
        bool operator!=(const const_iterator &other) const {
            return current != other.current;
        }

    private:
        Element *current;

        friend class SparseMatrix;
    };

    /**
     * @brief Restituisce un iteratore costante all'inizio della matrice (posizione 0,0).
     *
     * @return Un iteratore costante al primo elemento della matrice.
     */
    const_iterator begin() const {
        return const_iterator(head);
    }

    /**
     * @brief Restituisce un iteratore costante alla fine della matrice.
     *
     * @return Un iteratore costante alla posizione successiva all'ultimo elemento della matrice.
     */
    const_iterator end() const {
        return const_iterator(nullptr);
    }
};

/**
 * @brief Funzione globale per valutare un predicato su tutti gli elementi di una matrice.
 *
 * @tparam Matrix Tipo della matrice.
 * @tparam Equals Funtore per valutare l'uguaglianza tra due elementi.
 * @tparam Predicate Funtore per valutare il predicato.
 * @param M Matrice su cui valutare il predicato.
 * @param P Predicato da valutare.
 * @return Il numero di elementi per cui il predicato è vero.
 */
template <typename T, typename Equals, typename Predicate>
int evaluate(const SparseMatrix<T, Equals> &M, Predicate P) {
    int count = 0;
    for (int i = 0; i < M.getRows(); ++i) {
        for (int j = 0; j < M.getCols(); ++j) {
            if (P(M(i, j))) {
                ++count;
            }
        }
    }
    return count;
}

#endif // SPARSEMATRIX_HPP