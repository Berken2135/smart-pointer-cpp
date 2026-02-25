//MySmartPointer'ın mevcut uygulamasında potansiyel bir hata bulunmaktadır.
//Kullanıcı normal (ham) bir işaretçi kullanarak akıllı işaretçi nesnesi oluşturursa,
//aynı adres başka bir akıllı işaretçi oluşturmak için kullanılmadığı sürece her şey çalışır.

//Bu, orijinal işaretçinin taşınması veya kopyalanmasıyla olmaz.
//Sorunu çözmek için MySmartPointer<T> sınıf şablonunu değiştirin.


#include <iostream>

// Her raw pointer için tek bir kontrol bloğu
template <typename T>
struct ControlBlock {
    T* ptr;      // yönetilen gerçek pointer
    int count;   // kaç MySmartPointer bunu kullanıyor

    ControlBlock(T* p) : ptr(p), count(1) {}
};



template <typename T>
class MySmartPointer {
private:
    ControlBlock<T>* control; // bu smart pointer’ın kontrol bloğu

    // Tüm MySmartPointer'lar tarafından paylaşılan liste
    static ControlBlock<T>* blocks[100];
    static int blockCount;

    // Aynı raw pointer daha önce kullanılmış mı diye bakar
    ControlBlock<T>* findBlock(T* p) {
        for (int i = 0; i < blockCount; ++i) {
            if (blocks[i]->ptr == p)
                return blocks[i];
        }
        return 0;
    }

public:

//smart pointer’a geçersiz veya boş bir raw pointer verilirse güvenli bir şekilde
//“boş” nesne oluşturmayı sağlar
    // Raw pointer constructor
    MySmartPointer(T* p = 0) {
        if (!p) {
            control = 0;
            return;
        }

        // Aynı adres için daha önce kontrol bloğu var mı? make it work kısmı
        control = findBlock(p);

        if (control) {
            // Varsa sayaç artırılır (double delete önlenir)
            control->count++;
        } else {
            // Yoksa yeni kontrol bloğu oluşturulur
            control = new ControlBlock<T>(p);
            blocks[blockCount++] = control;
        }
    }
    // Copy constructor aynısını gğvenli şekilde paylaşmasını sağlar ve bunla problemi çözemezdik
    //çünkü raw pointer ın 2 kere sahiplenilmesiyle çıktı sorun ve reference countu artırarak
    //double deleteyi önlemek için kullandık
    MySmartPointer(const MySmartPointer& other) {
        control = other.control;
        if (control)
            control->count++; // aynı nesneyi paylaş ve bak doğru mu burası
    }

    // Destructor
    ~MySmartPointer() {
        if (!control) return;

        control->count--; // bir sahip azaldı

        if (control->count == 0) {
            // Artık kimse kullanmıyor -> güvenli delete
            delete control->ptr;
            delete control;
        }
    }

//raw pointer’ın işaret ettiği gerçek değere kolayca erişmek için
    // Dereference operator
    T& operator*() {
        return *(control->ptr);
    }


//smart pointer içindeki gerçek nesnenin üyelerine doğrudan erişim sağlamak için
    // Arrow operator
    T* operator->() {
        return control->ptr;
    }
};

//aynı raw pointer’ın tekrar kullanılmasını ve ownership paylaşımını sağlamak için kullanılmış.
// Static üyelerin tanımı
template <typename T>
ControlBlock<T>* MySmartPointer<T>::blocks[100];

template <typename T>
int MySmartPointer<T>::blockCount = 0;


int main() {
    int* p = new int(5);

    MySmartPointer<int> a(p);
    MySmartPointer<int> b(p); // aynı adres, artık BUG yok,make it work
    std::cout << *a << std::endl;


    return 0;
}

