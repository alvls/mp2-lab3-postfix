#ifndef __STACK_H__
#define __STACK_H__

const int MaxStackSize = 100;

template <class T>
class TStack
{
  T *pMem;
  int size;
  int top;
public:
  TStack(int _size)
  {
    size = _size;
    top = -1;
    if ((size < 1) || (size > MaxStackSize))
      throw size;
    pMem = new T[size];
  }
  ~TStack()
  {
    delete [] pMem;
  }
  TStack(const TStack& stack) : size(stack.size), top(stack.top)
  {
      pMem = new T[size];

      std::copy(stack.pMem, stack.pMem + top + 1, pMem);
  }
  TStack(TStack&& stack) noexcept : size(stack.size), top(stack.top)
  {
      pMem = stack.pMem;

      stack.pMem = nullptr;
      stack.top = -1;
      stack.size = 0;
  }
  TStack& operator=(const TStack& stack) 
  {
      if (this == &stack) { return *this; }

      size = stack.size;
      top = stack.top;

      delete[] pMem;
      pMem = new T[size];

      std::copy(stack.pMem, stack.pMem + top + 1, pMem);

      return *this;
  }
  TStack& operator=(TStack&& stack) noexcept
  {
      if (this == &stack) { return *this; }

      size = stack.size;
      top = stack.top;

      delete[] pMem;
      pMem = stack.pMem;
      stack.pMem = nullptr;
      stack.size = 0;
      stack.top = -1;

      return *this;
  }
  bool operator==(const TStack& stack) const {
      if (size != stack.size) { return false; }
      if (this == &stack) { return true; }

      for (int i = 0; i < size; i++) {
          if (pMem[i] != stack.pMem[i]) { return false; }
      }

      return true;
  }
  bool operator!=(const TStack& stack) const {
      return !(*this == stack);
  }

  T& Top() {
      if (Empty()) throw std::exception("stack is empty");
      return pMem[top];
  }
  const T& Top() const {
      if (Empty()) throw std::exception("stack is empty");
      return pMem[top];
  }
  bool Empty() { return top < 0; }
  bool Full() { return top + 1 >= size; }
  int Count() { return top + 1; }
  void Clear() { top = -1; }

  void Push(const T& val) {
      if (Full()) { throw top; }

      pMem[++top] = val;
  }

  void Push(T&& val) {
      if (Full()) { throw top; }

      pMem[++top] = std::move(val);
  }

  T Pop() {
      if (Empty()) { throw top; }

      return pMem[top--];
  }
};

#endif
