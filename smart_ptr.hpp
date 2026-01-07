#ifndef INCLUDED_SMART_PTR_HPP
#define INCLUDED_SMART_PTR_HPP

class counter {
  public:
    explicit counter() : m_count(0) {}
    ~counter() {}

    void increase() { ++m_count; }
    void decrease() { --m_count; }

    unsigned int get() const { return m_count; }

  private:
    counter(const counter&);
    counter& operator=(const counter&);

    unsigned int m_count;
};

template <typename T> class smart_ptr {
  public:
    explicit smart_ptr(T* ptr = nullptr) : m_counter(nullptr), m_ptr(ptr) {
        if (m_ptr != nullptr) {
            m_counter = new counter();
            m_counter->increase();
        }
    }

    smart_ptr(const smart_ptr<T>& p) {
        m_ptr = p.m_ptr;
        m_counter = p.m_counter;
        if (m_counter != nullptr) {
            m_counter->increase();
        }
    }

    ~smart_ptr() {
        if (m_counter != nullptr) {
            m_counter->decrease();
            if (m_counter->get() == 0) {
                delete m_counter;
                delete m_ptr;
            }
        }
    }

    T* get() const { return m_ptr; }
    unsigned int use_count() const {
        return m_counter == nullptr ? 0 : m_counter->get();
    }

    T& operator*() { return *m_ptr; }
    T* operator->() { return m_ptr; }
    const T& operator*() const { return *m_ptr; }
    const T* operator->() const { return m_ptr; }

    smart_ptr<T>& operator=(const smart_ptr<T>& other) {
        if (this == &other) {
            return *this;
        }
        smart_ptr<T> temp(other);
        swap(temp);
        return *this;
    }

  private:
    void swap(smart_ptr<T>& other) {
        counter* tmp_counter = m_counter;
        m_counter = other.m_counter;
        other.m_counter = tmp_counter;

        T* tmp_ptr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmp_ptr;
    }

    counter* m_counter;
    T* m_ptr;
};

#endif
