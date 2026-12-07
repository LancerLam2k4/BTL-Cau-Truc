
#ifndef DANHSACH_H
#define DANHSACH_H

#include <iostream>
using namespace std;

template <class T>
class DanhSach
{
private:
    struct Node
    {
        T data;
        Node *next;

        Node(const T &value)
        {
            data = value;
            next = nullptr;
        }
    };

    Node *head;
    int soLuong;

public:
    // Constructor
    DanhSach()
    {
        head = nullptr;
        soLuong = 0;
    }
    DanhSach(const DanhSach &) = delete;
    DanhSach &operator=(const DanhSach &) = delete;

    // Destructor
    ~DanhSach()
    {
        xoaTatCa();
    }

    // Lay so luong phan tu
    int kichThuoc() const
    {
        return soLuong;
    }

    // Kiem tra danh sach rong
    bool rong() const
    {
        return head == nullptr;
    }

    // Them phan tu vao cuoi danh sach
    void themCuoi(const T &value)
    {
        Node *p = new Node(value);

        if (head == nullptr)
        {
            head = p;
        }
        else
        {
            Node *temp = head;

            while (temp->next != nullptr)
            {
                temp = temp->next;
            }

            temp->next = p;
        }

        soLuong++;
    }

    // Them phan tu vao dau danh sach
    void themDau(const T &value)
    {
        Node *p = new Node(value);

        p->next = head;
        head = p;

        soLuong++;
    }

    // Xoa phan tu theo dieu kien
    template <class DieuKien>
    bool xoaNeu(DieuKien dieuKien)
    {
        Node *current = head;
        Node *previous = nullptr;

        while (current != nullptr)
        {
            if (dieuKien(current->data))
            {
                if (previous == nullptr)
                {
                    head = current->next;
                }
                else
                {
                    previous->next = current->next;
                }

                delete current;
                soLuong--;
                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    // Tim phan tu theo dieu kien
    template <class DieuKien>
    T *timKiem(DieuKien dieuKien)
    {
        Node *temp = head;

        while (temp != nullptr)
        {
            if (dieuKien(temp->data))
            {
                return &(temp->data);
            }

            temp = temp->next;
        }

        return nullptr;
    }

    // Duyet danh sach
    template <class HamXuLy>
    void duyet(HamXuLy hamXuLy)
    {
        Node *temp = head;

        while (temp != nullptr)
        {
            hamXuLy(temp->data);
            temp = temp->next;
        }
    }

    // Sap xep danh sach bang Bubble Sort
    template <class SoSanh>
    void sapXep(SoSanh soSanh)
    {
        if (head == nullptr || head->next == nullptr)
        {
            return;
        }

        bool daHoanDoi;

        do
        {
            daHoanDoi = false;
            Node *current = head;

            while (current->next != nullptr)
            {
                if (soSanh(current->data, current->next->data))
                {
                    T temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;

                    daHoanDoi = true;
                }

                current = current->next;
            }

        } while (daHoanDoi);
    }

    // Xoa toan bo danh sach
    void xoaTatCa()
    {
        Node *temp;

        while (head != nullptr)
        {
            temp = head;
            head = head->next;

            delete temp;
        }

        soLuong = 0;
    }
    void hoanDoi(DanhSach<T> &ds) noexcept
    {
        Node *tempHead = head;
        head = ds.head;
        ds.head = tempHead;

        int tempSize = soLuong;
        soLuong = ds.soLuong;
        ds.soLuong = tempSize;
    }
};

#endif
