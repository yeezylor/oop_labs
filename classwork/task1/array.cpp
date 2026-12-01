template<typename T>
Array<T>::Array(const Array& arr)
    : CountedObject(arr), size_(arr.size_) {
    auto data = std::make_unique<T[]>(size_);
    for (std::size_t i = 0; i < size_; ++i)
        data[i] = arr.data_[i];
    data_ = data.release();
}

template<typename T>
Array<T>::~Array() {
    delete[] data_;
}

template<typename T>
std::size_t Array<T>::size() const {
    return size_;
}

template<typename T>
Array<T>& Array<T>::operator=(const Array& arr) {
    if (this == &arr) return *this;
    auto data = std::make_unique<T[]>(arr.size_);
    for (std::size_t i = 0; i < arr.size_; ++i)
        data[i] = arr.data_[i];
    delete[] data_;
    data_ = data.release();
    size_ = arr.size_;
    return *this;
}

template<typename T>
T& Array<T>::operator[](std::size_t index) {
    return data_[index];
}

template<typename T>
const T& Array<T>::operator[](std::size_t index) const {
    return data_[index];
}

template<typename T>
bool Array<T>::operator==(const Array& other) const {
    if (size_ != other.size_) return false;
    for (std::size_t i = 0; i < size_; ++i)
        if (!(data_[i] == other.data_[i])) return false;
    return true;
}

template<typename T>
bool Array<T>::operator!=(const Array& other) const {
    return !operator==(other);
}

template<typename T>
void Array<T>::clear() {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
}

template<typename T>
void Array<T>::put(std::size_t index, T value) {
    if (index == std::numeric_limits<std::size_t>::max())
        throw std::length_error("Index too large");
    std::size_t new_size = index >= size_ ? index + 1 : size_;
    auto data = std::make_unique<T[]>(new_size);
    for (std::size_t i = 0; i < size_; ++i)
        data[i] = data_[i];
    data[index] = value;
    delete[] data_;
    data_ = data.release();
    size_ = new_size;
}

template<typename T>
T Array<T>::get(std::size_t index) const {
    if (index >= size_) return T{};
    return data_[index];
}

template<typename T>
void Array<T>::add(T value) {
    put(size_, value);
}

template<typename T>
T* Array<T>::begin() {
    return data_;
}

template<typename T>
T* Array<T>::end() {
    return size_ == 0 ? data_ : data_ + size_;
}

template<typename T>
List<T>::~List() {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

template<typename T>
void List<T>::add(T value) {
    Node* node = new Node{ value, nullptr };
    if (!head) {
        head = node;
    }
    else {
        Node* current = head;
        while (current->next)
            current = current->next;
        current->next = node;
    }
    ++size_;
}

template<typename T>
std::size_t List<T>::size() const {
    return size_;
}

template<typename T>
List<T>::Iterator::Iterator(Node* node) : current_(node) {}

template<typename T>
T& List<T>::Iterator::operator*() const {
    return current_->data;
}

template<typename T>
typename List<T>::Iterator& List<T>::Iterator::operator++() {
    current_ = current_->next;
    return *this;
}

template<typename T>
bool List<T>::Iterator::operator!=(const Iterator& other) const {
    return current_ != other.current_;
}

template<typename T>
typename List<T>::Iterator List<T>::begin() {
    return Iterator(head);
}

template<typename T>
typename List<T>::Iterator List<T>::end() {
    return Iterator(nullptr);
}

template<typename T>
std::unique_ptr<Container<T>> create(const std::string& name) {
    if (name == "Array") return std::make_unique<Array<T>>();
    if (name == "List") return std::make_unique<List<T>>();
    return nullptr;
}
