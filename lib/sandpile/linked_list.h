template<typename T>
class LinkedList {
public:
    void PushBack(T value) {
        Node* element = new Node(value);
        size++;
        element->prev = tail;
        if (tail != nullptr)
            tail->next = element;
        if (start == nullptr) {
            start = element;
        }
        tail = element;
    }
    T PopBack() {
        if (size == 0) {
            throw std::out_of_range("List is empty!");
        }
        size--;
        T value = tail->value;
        if (size == 0) {
            delete tail;
            start = tail = nullptr;
            return value;
        }
        Node* to_be_deleted = tail;
        tail = tail->prev;
        delete to_be_deleted;
        return value;
    }
    void Clear() {
        while (size > 0) {
            PopBack();
        }
    }
    size_t Size() const {
        return size;
    }
    LinkedList() {
        start = tail = nullptr;
        size = 0;
    }
    ~LinkedList() {
        Clear();
    }
private:
    struct Node {
        T value;
        Node* next;
        Node* prev;
        Node(T value) {
            this->value = value;
            this->prev = this->next = nullptr;
        }
    };
    Node* start;
    Node* tail;
    size_t size;
};