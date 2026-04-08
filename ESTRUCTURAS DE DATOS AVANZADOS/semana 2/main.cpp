#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <stdio.h>
#include "resource.h"

HINSTANCE hInst;

class Punto {
public:
    int x, y, z;
    Punto(int _x = 0, int _y = 0, int _z = 0) : x(_x), y(_y), z(_z) {}
};

class Nodo {
public:
    Punto P;
    int eje; // 0:X, 1:Y, 2:Z
    Nodo *Izq, *Der;
    Nodo(Punto _P, int e = 0, Nodo *Iz = NULL, Nodo *De = NULL) 
        : P(_P), eje(e), Izq(Iz), Der(De) {}
};

class AKDtree {
public:
    Nodo *Raiz;
    AKDtree() : Raiz(NULL) {}

    void Insertar(Punto PP) { Ins(PP, Raiz, 0); }

    void Ins(Punto PP, Nodo *&R, int e) {
        if (R == NULL)
            R = new Nodo(PP, e);
        else {
            bool irIzquierda = false;
            if (R->eje == 0) irIzquierda = (PP.x < R->P.x);
            else if (R->eje == 1) irIzquierda = (PP.y < R->P.y);
            else irIzquierda = (PP.z < R->P.z);

            if (irIzquierda) Ins(PP, R->Izq, (R->eje + 1) % 3);
            else Ins(PP, R->Der, (R->eje + 1) % 3);
        }
    }

    // Dibuja el diagrama de arbol a la derecha
    void DibujarEstructura(HDC hdc, Nodo *R, int x, int y, int dist) {
        if (R == NULL) return;
        char bufferPos[40], bufferEje[15];
        sprintf(bufferPos, "(%d,%d,%d)", R->P.x, R->P.y, R->P.z);
        
        if (R->eje == 0) sprintf(bufferEje, "W: 1 (X)");
        else if (R->eje == 1) sprintf(bufferEje, "W: 0 (Y)");
        else sprintf(bufferEje, "W: 2 (Z)");

        if (R->Izq != NULL) {
            MoveToEx(hdc, x, y, NULL);
            LineTo(hdc, x - dist, y + 60);
            DibujarEstructura(hdc, R->Izq, x - dist, y + 60, dist / 2);
        }
        if (R->Der != NULL) {
            MoveToEx(hdc, x, y, NULL);
            LineTo(hdc, x + dist, y + 60);
            DibujarEstructura(hdc, R->Der, x + dist, y + 60, dist / 2);
        }

        HBRUSH hOld = (HBRUSH)SelectObject(hdc, CreateSolidBrush(RGB(255, 255, 255)));
        Ellipse(hdc, x - 32, y - 20, x + 32, y + 30);
        DeleteObject(SelectObject(hdc, hOld));

        TextOut(hdc, x - 28, y - 15, bufferPos, strlen(bufferPos));
        COLORREF oldC = SetTextColor(hdc, RGB(0, 0, 200));
        TextOut(hdc, x - 20, y + 5, bufferEje, strlen(bufferEje));
        SetTextColor(hdc, oldC);
    }

    // Dibuja los cortes en el plano de la izquierda
    void MosW(HDC hdc, int xi, int yi, int xf, int yf, Nodo *R) {
        if (R == NULL) return;
        int xx = R->P.x;
        int yy = R->P.y;
        HPEN hPen;

        if (R->eje == 0) { // Corte X (Vertical Rojo)
            hPen = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
            SelectObject(hdc, hPen);
            MoveToEx(hdc, xx, yi, NULL); LineTo(hdc, xx, yf);
            DeleteObject(hPen);
            MosW(hdc, xi, yi, xx, yf, R->Izq);
            MosW(hdc, xx, yi, xf, yf, R->Der);
        } 
        else if (R->eje == 1) { // Corte Y (Horizontal Azul)
            hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 255));
            SelectObject(hdc, hPen);
            MoveToEx(hdc, xi, yy, NULL); LineTo(hdc, xf, yy);
            DeleteObject(hPen);
            MosW(hdc, xi, yi, xf, yy, R->Izq);
            MosW(hdc, xi, yy, xf, yf, R->Der);
        } 
        else { // Corte Z (Marca Verde)
            hPen = CreatePen(PS_SOLID, 2, RGB(0, 180, 0));
            SelectObject(hdc, hPen);
            MoveToEx(hdc, xx-5, yy-5, NULL); LineTo(hdc, xx+5, yy+5);
            MoveToEx(hdc, xx+5, yy-5, NULL); LineTo(hdc, xx-5, yy+5);
            DeleteObject(hPen);
            MosW(hdc, xi, yi, xf, yf, R->Izq);
            MosW(hdc, xi, yi, xf, yf, R->Der);
        }
        // Punto fisico
        Ellipse(hdc, xx-3, yy-3, xx+3, yy+3);
    }
};

AKDtree Arbol;
int pxi = 20, pyi = 60, pxf = 340, pyf = 360;

BOOL CALLBACK DlgMain(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_INITDIALOG:
        SetDlgItemInt(hwndDlg, EDITZ, 50, FALSE);
        return TRUE;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwndDlg, &ps);
        Rectangle(hdc, pxi, pyi, pxf, pyf);
        Arbol.MosW(hdc, pxi, pyi, pxf, pyf, Arbol.Raiz);
        TextOut(hdc, 400, 20, "Estructura Logica KD-Tree 3D:", 29);
        Arbol.DibujarEstructura(hdc, Arbol.Raiz, 580, 60, 100);
        EndPaint(hwndDlg, &ps);
        return TRUE;
    }

    case WM_LBUTTONDOWN: {
        int xPos = GET_X_LPARAM(lParam);
        int yPos = GET_Y_LPARAM(lParam);
        int zPos = GetDlgItemInt(hwndDlg, EDITZ, NULL, FALSE);
        if (xPos < pxf && xPos > pxi && yPos < pyf && yPos > pyi) {
            Arbol.Insertar(Punto(xPos, yPos, zPos));
            InvalidateRect(hwndDlg, NULL, TRUE);
        }
        return TRUE;
    }

    case WM_MOUSEMOVE: {
        SetDlgItemInt(hwndDlg, EDITX, GET_X_LPARAM(lParam), FALSE);
        SetDlgItemInt(hwndDlg, EDITY, GET_Y_LPARAM(lParam), FALSE);
        return TRUE;
    }

    case WM_CLOSE:
        EndDialog(hwndDlg, 0);
        return TRUE;
    }
    return FALSE;
}

int APIENTRY WinMain(HINSTANCE h, HINSTANCE p, LPSTR c, int s) {
    InitCommonControls();
    return DialogBox(h, MAKEINTRESOURCE(DLG_MAIN), NULL, (DLGPROC)DlgMain);
}