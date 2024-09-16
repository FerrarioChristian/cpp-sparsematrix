#include "SparseMatrix.hpp"
#include <cassert>
#include <iostream>

struct Person {
    int id;
    std::string name;
    std::string surname;

    bool operator==(const Person &other) const {
        return id == other.id && name == other.name && surname == other.surname;
    }

    bool operator!=(const Person &other) const {
        return !(*this == other);
    }
};

/**
 * @brief Funtore per determinare l'uguaglianza tra due Person.
 */
struct equal_person {
    bool operator()(const Person &p1, const Person &p2) const {
        return p1 == p2 && p1.name == p2.name && p1.surname == p2.surname;
    }
};

/**
 * @brief Funtore per determinare l'uguaglianza tra due interi.
 */
struct equal_int {
    /**
     * @brief Determina se due interi sono uguali.
     *
     * @param a Primo intero da confrontare.
     * @param b Secondo intero da confrontare.
     * @return true se i due interi sono uguali, false altrimenti.
     */
    bool operator()(int a, int b) const {
        return a == b;
    }
};

/**
 * @brief Funtore per determinare l'uguaglianza tra due Stringhe.
 */
struct equal_string {
    bool operator()(const std::string &s1, const std::string &s2) const {
        return s1 == s2;
    }
};

void testGetRows() {
    SparseMatrix<int, equal_int> mat(5, 4, 0);
    assert(mat.getRows() == 5);

    SparseMatrix<int, equal_int> mat2(10, 4, 0);
    assert(mat2.getRows() == 10);

    std::cout << "Test getRows: passed" << std::endl;
}

void testGetCols() {
    SparseMatrix<int, equal_int> mat(5, 4, 0);
    assert(mat.getCols() == 4);

    SparseMatrix<int, equal_int> mat2(5, 10, 0);
    assert(mat2.getCols() == 10);

    std::cout << "Test getCols: passed" << std::endl;
}

void testGetDefaultValue() {
    SparseMatrix<int, equal_int> mat(5, 4, 0);
    assert(mat.getDefaultValue() == 0);

    SparseMatrix<int, equal_int> mat2(5, 4, 10);
    assert(mat2.getDefaultValue() == 10);

    assert(mat2(0, 0) == mat2.getDefaultValue());

    std::cout << "Test getDefaultValue: passed" << std::endl;
}

void testGetDefaultValueWithPerson() {
    Person default_person = {0, "", ""};
    SparseMatrix<Person, equal_person> mat(5, 4, default_person);
    assert(mat.getDefaultValue() == default_person);

    Person p = {1, "Alice", "Rossi"};
    SparseMatrix<Person, equal_person> mat2(5, 4, p);
    assert(mat2.getDefaultValue() == p);

    std::cout << "Test getDefaultValue with Person: passed" << std::endl;
}

void testSize() {
    SparseMatrix<int, equal_int> mat(5, 4, 0);

    mat.set(1, 1, 10);
    mat.set(2, 2, 20);
    mat.set(3, 3, 0);

    assert(mat.size() == 2);

    std::cout << "Test size: passed" << std::endl;
}

void testSizeWithPerson() {
    Person default_person = {0, "", ""};
    SparseMatrix<Person, equal_person> mat(5, 4, default_person);

    Person p1 = {1, "Alice", "Rossi"};
    Person p2 = {2, "Bob", "Verdi"};

    mat.set(1, 1, p1);
    mat.set(2, 2, p2);
    mat.set(3, 3, default_person);

    assert(mat.size() == 2);

    std::cout << "Test size with Person: passed" << std::endl;
}

void testClear() {
    SparseMatrix<int, equal_int> mat(5, 4, 0);

    mat.set(1, 1, 10);
    mat.set(2, 2, 20);

    mat.clear();
    assert(mat.size() == 0);
    assert(mat(1, 1) == 0);

    std::cout << "Test clear: passed" << std::endl;
}

void testClearWithPerson() {
    Person default_person = {0, "", ""};
    SparseMatrix<Person, equal_person> mat(5, 4, default_person);

    Person p1 = {1, "Alice", "Rossi"};
    Person p2 = {2, "Bob", "Verdi"};

    mat.set(1, 1, p1);
    mat.set(2, 2, p2);

    mat.clear();
    assert(mat.size() == 0);
    assert(mat(1, 1) == default_person);

    std::cout << "Test clear with Person: passed" << std::endl;
}

void testDefaultConstructor() {
    SparseMatrix<int, equal_int> mat;
    assert(mat.getRows() == 1);
    assert(mat.getCols() == 1);
    assert(mat.getDefaultValue() == 0);
    assert(mat(0, 0) == mat.getDefaultValue());

    std::cout << "Test default constructor: passed" << std::endl;
}

void testCopyConstructor() {
    SparseMatrix<int, equal_int> mat1(5, 4, 0);

    mat1.set(1, 1, 10);
    mat1.set(2, 2, 20);

    SparseMatrix<int, equal_int> mat2(mat1);

    assert(mat2(1, 1) == 10);
    assert(mat2(2, 2) == 20);
    assert(mat2.size() == 2);
    assert(mat1.getRows() == mat2.getRows());
    assert(mat1.getCols() == mat2.getCols());
    assert(mat1.getDefaultValue() == mat2.getDefaultValue());

    std::cout << "Test copy constructor: passed" << std::endl;
}

void testCopyConstructorWithPerson() {
    Person default_person = {0, "", ""};
    SparseMatrix<Person, equal_person> mat1(5, 4, default_person);

    Person p1 = {1, "Alice", "Rossi"};
    Person p2 = {2, "Bob", "Verdi"};

    mat1.set(1, 1, p1);
    mat1.set(2, 2, p2);

    SparseMatrix<Person, equal_person> mat2(mat1);

    assert(mat2(1, 1) == p1);
    assert(mat2(2, 2) == p2);
    assert(mat2.size() == 2);

    std::cout << "Test copy constructor with Person: passed" << std::endl;
}

void testDestructor() {
    SparseMatrix<int, equal_int> *mat = new SparseMatrix<int, equal_int>(5, 4, 0);

    mat->set(1, 1, 10);
    mat->set(2, 2, 20);

    assert(mat->size() == 2);
    delete mat;
    mat = nullptr;

    std::cout << "Test destructor: passed" << std::endl;
}

void testAssignmentOperator() {
    SparseMatrix<int, equal_int> mat1(5, 4, 0);
    SparseMatrix<int, equal_int> mat2(5, 4, 0);

    mat1.set(1, 1, 10);
    mat1.set(2, 2, 20);

    mat2 = mat1;

    assert(mat2(1, 1) == 10);
    assert(mat2(2, 2) == 20);
    assert(mat2.size() == 2);

    std::cout << "Test assignment operator: passed" << std::endl;
}

void testAssignmentOperatorWithPerson() {
    Person default_person = {0, "", ""};
    SparseMatrix<Person, equal_person> mat1(5, 4, default_person);
    SparseMatrix<Person, equal_person> mat2(5, 4, default_person);

    Person p1 = {1, "Alice", "Rossi"};
    Person p2 = {2, "Bob", "Verdi"};

    mat1.set(1, 1, p1);
    mat1.set(2, 2, p2);

    mat2 = mat1;

    assert(mat2(1, 1) == p1);
    assert(mat2(2, 2) == p2);
    assert(mat2.size() == 2);

    std::cout << "Test assignment operator with Person: passed" << std::endl;
}

void testIterator() {
    SparseMatrix<int, equal_int> mat(5, 4, 0);

    mat.set(0, 0, 10);
    mat.set(1, 1, 20);
    mat.set(2, 2, 30);

    SparseMatrix<int, equal_int>::const_iterator it = mat.begin();
    SparseMatrix<int, equal_int>::const_iterator end = mat.end();

    assert(it != end);
    assert((*it).row == 0 && (*it).col == 0 && (*it).value == 10);
    ++it;
    assert((*it).row == 1 && (*it).col == 1 && (*it).value == 20);
    ++it;
    assert((*it).row == 2 && (*it).col == 2 && (*it).value == 30);
    ++it;
    assert(it == end);

    std::cout << "Test iterator passed" << std::endl;
}

void testInsertAndAccessWithInt() {
    SparseMatrix<int, equal_int> mat(3, 3, 0);

    assert(mat(0, 0) == 0);
    assert(mat(2, 2) == 0);
    assert(mat(1, 1) == 0);

    mat.set(0, 0, 10);
    mat.set(1, 1, 20);
    mat.set(2, 2, 30);

    assert(mat(0, 0) == 10);
    assert(mat(1, 1) == 20);
    assert(mat(2, 2) == 30);

    assert(mat(0, 1) == 0);
    assert(mat(1, 0) == 0);

    mat.set(1, 1, 25);
    assert(mat(1, 1) == 25);

    mat.set(0, 0, 0);
    assert(mat(0, 0) == 0);
    mat.set(2, 1, 15);
    assert(mat(2, 1) == 15);

    std::cout << "Test insert and access with int: passed" << std::endl;
}

void testInsertAndAccessWithStrings() {
    SparseMatrix<std::string, equal_string> mat(2, 2, "default");

    assert(mat(0, 0) == "default");
    assert(mat(1, 1) == "default");

    mat.set(0, 0, "Hello");
    mat.set(1, 1, "World");

    assert(mat(0, 0) == "Hello");
    assert(mat(1, 1) == "World");

    assert(mat(0, 1) == "default");
    assert(mat(1, 0) == "default");

    mat.set(1, 1, "C++");
    assert(mat(1, 1) == "C++");

    mat.set(0, 0, "default");
    assert(mat(0, 0) == "default");

    std::cout << "Test insert and access with Strings: passed" << std::endl;
}

void testInsertAndAccessWithPerson() {

    Person default_person = {0, "", ""};
    SparseMatrix<Person, equal_person> mat(2, 2, default_person);

    assert(mat(0, 0) == default_person);
    assert(mat(1, 1) == default_person);

    Person p1 = {1, "Mario", "Rossi"};
    Person p2 = {2, "Luigi", "Verdi"};

    mat.set(0, 0, p1);
    mat.set(1, 1, p2);
    mat.set(0, 1, {0, "", "Bianchi"});

    assert(mat(0, 0) == p1);
    assert(mat(1, 1) == p2);

    assert(mat(0, 1) != default_person);
    assert(mat(1, 0) == default_person);

    Person p3 = {3, "Anna", "Bianchi"};
    mat.set(1, 1, p3);
    assert(mat(1, 1) == p3);

    mat.set(0, 0, default_person);
    assert(mat(0, 0) == default_person);

    std::cout << "Test insert and access with Person: passed" << std::endl;
}

void testIteratorIncrements() {
    SparseMatrix<int, equal_int> mat(3, 3, 0);
    mat.set(0, 0, 10);
    mat.set(1, 1, 20);
    mat.set(2, 2, 30);

    auto it = mat.begin();
    assert(it->row == 0 && it->col == 0 && it->value == 10);

    ++it;
    assert(it->row == 1 && it->col == 1 && it->value == 20);

    it++;
    assert(it->row == 2 && it->col == 2 && it->value == 30);

    assert(it->row == 2);
    assert(it->col == 2);
    assert(it->value == 30);

    std::cout << "Test iterator increment(s): passed" << std::endl;
}

void testIteratorWithInt() {
    SparseMatrix<int, equal_int> mat(3, 3, 0);
    mat.set(0, 0, 1);
    mat.set(1, 1, 2);
    mat.set(2, 2, 3);

    auto it = mat.begin();
    assert((it != mat.end() && it->row == 0 && it->col == 0 && it->value == 1));
    ++it;
    assert((it != mat.end() && it->row == 1 && it->col == 1 && it->value == 2));
    ++it;
    assert((it != mat.end() && it->row == 2 && it->col == 2 && it->value == 3));
    ++it;
    assert(it == mat.end());

    std::cout << "Test iterator with int: passed" << std::endl;
}

void testIteratorWithString() {
    SparseMatrix<std::string, equal_string> mat(3, 3, "");
    mat.set(0, 0, "Hello");
    mat.set(1, 1, "World");
    mat.set(2, 2, "!");

    auto it = mat.begin();
    assert((it != mat.end() && it->row == 0 && it->col == 0 && it->value == "Hello"));
    ++it;
    assert((it != mat.end() && it->row == 1 && it->col == 1 && it->value == "World"));
    ++it;
    assert((it != mat.end() && it->row == 2 && it->col == 2 && it->value == "!"));
    ++it;
    assert((it == mat.end()));

    std::cout << "Test iterator with string test: passed" << std::endl;
}

void testIteratorWithPerson() {
    SparseMatrix<Person, equal_person> mat(3, 3, Person{0, "", ""});
    mat.set(0, 0, Person{1, "John", "Doe"});
    mat.set(1, 1, Person{2, "Jane", "Doe"});
    mat.set(2, 2, Person{3, "Jim", "Beam"});

    auto it = mat.begin();
    assert((it != mat.end() && it->row == 0 && it->col == 0 && it->value == Person{1, "John", "Doe"}));
    ++it;
    assert((it != mat.end() && it->row == 1 && it->col == 1 && it->value == Person{2, "Jane", "Doe"}));
    ++it;
    assert((it != mat.end() && it->row == 2 && it->col == 2 && it->value == Person{3, "Jim", "Beam"}));
    ++it;
    assert(it == mat.end());

    std::cout << "Test iterator with Person: passed" << std::endl;
}

void testIteratorEquality() {
    SparseMatrix<int, equal_int> mat(3, 3, 0);
    mat.set(0, 0, 1);
    mat.set(1, 1, 2);
    mat.set(2, 2, 3);

    auto it1 = mat.begin();
    auto it2 = mat.begin();
    auto itEnd = mat.end();

    assert(it1 == it2);

    ++it1;

    assert(it1 != it2);
    assert(it1 != itEnd);

    ++it1;
    ++it1;

    assert(it1 == itEnd);

    std::cout << "Test iterator equality: passed" << std::endl;
}

void testIteratorAssignment() {
    SparseMatrix<int, equal_int> mat1(3, 3, 0);
    mat1.set(0, 0, 10);
    mat1.set(1, 1, 20);
    mat1.set(2, 2, 30);

    SparseMatrix<int, equal_int> mat2(3, 3, 0);

    mat2 = mat1;

    assert(mat2(0, 0) == 10);
    assert(mat2(1, 1) == 20);
    assert(mat2(2, 2) == 30);

    assert(mat2.getRows() == mat1.getRows());
    assert(mat2.getCols() == mat1.getCols());

    mat2.set(0, 0, 99);
    assert(mat2(0, 0) == 99);
    assert(mat1(0, 0) == 10);

    std::cout << "Test assignment operator: passed" << std::endl;
}

void testIteratorDereference() {
    SparseMatrix<int, equal_int> mat(3, 3, 0);
    mat.set(0, 0, 10);
    mat.set(1, 1, 20);
    mat.set(2, 2, 30);

    SparseMatrix<int, equal_int>::const_iterator it = mat.begin();

    assert((*it).row == 0);
    assert((*it).col == 0);
    assert((*it).value == 10);

    ++it;

    assert((*it).row == 1);
    assert((*it).col == 1);
    assert((*it).value == 20);

    ++it;

    assert((*it).row == 2);
    assert((*it).col == 2);
    assert((*it).value == 30);

    std::cout << "Test iterator dereference: passed" << std::endl;
}

void testEvaluateWithInt() {
    SparseMatrix<int, equal_int> mat(3, 3, 0);

    mat.set(0, 0, 1);
    mat.set(1, 1, 2);
    mat.set(2, 2, 3);

    auto isGreaterThanOne = [](int value) { return value > 1; };
    auto isEqualToOne = [](int value) { return value == 1; };
    auto isLessThatThanFive = [](int value) { return value < 5; };

    int countGreaterThanOne = evaluate(mat, isGreaterThanOne);
    int countEqualToOne = evaluate(mat, isEqualToOne);
    int countLessThanFive = evaluate(mat, isLessThatThanFive);

    assert(countGreaterThanOne == 2);
    assert(countEqualToOne == 1);
    assert(countLessThanFive == 9);

    std::cout << "Test evaluate with int passed" << std::endl;
}

void testEvaluateWithString() {
    SparseMatrix<std::string, equal_string> mat(3, 3, "");

    mat.set(0, 0, "hello");
    mat.set(1, 1, "world");
    mat.set(2, 2, "test");

    auto startsWithH = [](const std::string &value) { return value[0] == 'h'; };
    auto hasLengthFour = [](const std::string &value) { return value.length() == 4; };
    auto hasLengthZero = [](const std::string &value) { return value.length() == 0; };
    auto isDefaultValue = [](const std::string &value) { return value == ""; };
    auto isDifferentFromString = [](const std::string &value) { return value != "string"; };

    int countStartsWithH = evaluate(mat, startsWithH);
    int countHasLengthFour = evaluate(mat, hasLengthFour);
    int countHasLengthZero = evaluate(mat, hasLengthZero);
    int countIsDefaultValue = evaluate(mat, isDefaultValue);
    int countIsDifferentFromString = evaluate(mat, isDifferentFromString);

    assert(countStartsWithH == 1);
    assert(countHasLengthFour == 1);
    assert(countHasLengthZero != 0);
    assert(countIsDefaultValue == 6);
    assert(countIsDifferentFromString == 9);

    std::cout << "Test evaluate with string passed" << std::endl;
}

void testEvaluateWithPerson() {
    SparseMatrix<Person, equal_person> mat(3, 3, {0, "", ""});

    Person p1 = {1, "Alice", "Smith"};
    Person p2 = {2, "Bob", "Jones"};
    Person p3 = {3, "Charlie", "Brown"};

    mat.set(0, 0, p1);
    mat.set(1, 1, p2);
    mat.set(2, 2, p3);

    auto isNamedAlice = [](const Person &p) { return p.name == "Alice"; };
    auto isIdGreaterThanOne = [](const Person &p) { return p.id > 1; };
    auto isDifferentFromMarioRossi = [](const Person &p) { return p != Person{1, "Mario", "Rossi"}; };

    int countNamedAlice = evaluate(mat, isNamedAlice);
    int countIdGreaterThanOne = evaluate(mat, isIdGreaterThanOne);
    int countDifferentFromMarioRossi = evaluate(mat, isDifferentFromMarioRossi);

    assert(countNamedAlice == 1);
    assert(countIdGreaterThanOne == 2);
    assert(countDifferentFromMarioRossi == 9);

    std::cout << "Test evaluate with Person passed" << std::endl;
}

void testConstAccess() {
    SparseMatrix<int, equal_int> mat(3, 3, 0);
    mat.set(1, 1, 5);

    const SparseMatrix<int, equal_int> &constMat = mat;

    assert(constMat(1, 1) == 5);
    assert(constMat(0, 0) == 0);
    assert(constMat.getRows() == 3);
    assert(constMat.getCols() == 3);
    assert(constMat.getDefaultValue() == 0);

    std::cout << "Test const access passed" << std::endl;
}

void testConstIterator() {
    SparseMatrix<int, equal_int> mat(3, 3, 0);
    mat.set(0, 0, 10);
    mat.set(1, 1, 20);
    mat.set(2, 2, 30);

    const SparseMatrix<int, equal_int> &constMat = mat;

    SparseMatrix<int, equal_int>::const_iterator it = constMat.begin();
    SparseMatrix<int, equal_int>::const_iterator end = constMat.end();

    for (; it != end; ++it) {
        const auto &elem = *it;
        assert(elem.value == 10 || elem.value == 20 || elem.value == 30);
        /*
         elem.value = 0;                      // Non deve essere possibile modificare il valore
         constMat.set(elem.row, elem.col, 5); // Non deve essere possibile modificare il valore
        */
    }

    std::cout << "Test const iterator passed" << std::endl;
}

void testConstMethodRestrictions() {
    SparseMatrix<int, equal_int> mat(3, 3, 0);

    /*
    // Il seguente codice NON dovrebbe compilare, poiché si sta cercando di modificare un oggetto const
    const SparseMatrix<int, equal_int> &constMat = mat;
    constMat.set(0, 0, 5);
    */

    std::cout << "Test const method restrictions passed" << std::endl;
}

void testBasicConstOperations() {
    SparseMatrix<int, equal_int> mat(4, 4, 0);

    mat.set(1, 1, 10);
    mat.set(2, 2, 20);
    mat.set(3, 3, 30);

    const SparseMatrix<int, equal_int> &constMat = mat;

    assert(constMat.getRows() == 4);
    assert(constMat.getCols() == 4);
    assert(constMat(1, 1) == 10);
    assert(constMat(2, 2) == 20);
    assert(constMat(3, 3) == 30);
    assert(constMat(0, 0) == 0);

    for (auto it = constMat.begin(); it != constMat.end(); ++it) {
        const auto &elem = *it;
        assert(elem.value == 10 || elem.value == 20 || elem.value == 30);
    }

    std::cout << "Test basic const operations passed" << std::endl;
}

int main() {
    testGetRows();
    testGetCols();
    testGetDefaultValue();
    testGetDefaultValueWithPerson();
    testSize();
    testSizeWithPerson();
    testClear();
    testClearWithPerson();

    testDefaultConstructor();
    testCopyConstructor();
    testCopyConstructorWithPerson();
    testDestructor();
    testAssignmentOperator();
    testAssignmentOperatorWithPerson();

    testInsertAndAccessWithInt();
    testInsertAndAccessWithStrings();
    testInsertAndAccessWithPerson();

    testIteratorIncrements();
    testIteratorWithInt();
    testIteratorWithString();
    testIteratorWithPerson();
    testIteratorEquality();
    testIteratorAssignment();
    testIteratorDereference();

    testEvaluateWithInt();
    testEvaluateWithString();
    testEvaluateWithPerson();

    testConstAccess();
    testConstIterator();
    testConstMethodRestrictions();
    testBasicConstOperations();

    return 0;
}