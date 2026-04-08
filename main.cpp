#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <stdio.h>
#include "resource.h"

// Forzamos el uso de librerias de Windows GDI
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "comctl32.lib")

HINSTANCE hInst;

class Punto {
public:
    int x, y;
    Punto(int _x = 0, int _y = 0) : x(_x), y(_y) {}
};

class Nodo {
public:
    Punto P;
    int eje; // 0 para X, 1 para Y
    Nodo *Izq, *Der;
    Nodo(Punto _P, int e = 0, Nodo *Iz = NULL, Nodo *De = NULL) 
        : P(_P), eje(e), Izq(Iz), Der(De) {}
};

class A2Dtree {
public:
    Nodo *Raiz;
    A2Dtree() : Raiz(NULL) {}

    void Insertar(Punto PP) { Ins(PP, Raiz, 0); }

    void Ins(Punto PP, Nodo *&R, int e) {
        if (R == NULL)
            R = new Nodo(PP, e);
        else {
            if (R->eje == 0) { // Particion Vertical (Eje X)
                if (PP.x < R->P.x) Ins(PP, R->Izq, 1);
                else Ins(PP, R->Der, 1);
            } else { // Particion Horizontal (Eje Y)
                if (PP.y < R->P.y) Ins(PP, R->Izq, 0);
                else Ins(PP, R->Der, 0);
            }
        }
    }

    void MostrarW(HDC hdc, int xi, int yi, int xf, int yf) { MosW(hdc, xi, yi, xf, yf, Raiz); }

    void MosW(HDC hdc, int xi, int yi, int xf, int yf, Nodo *R) {
        if (R != NULL) {
            int xx = R->P.x;
            int yy = R->P.y;
            HPEN hPen;

            if (R->eje == 0) { // Linea Roja (X)
                hPen = CreatePen(PS_DOT, 1, RGB(255, 0, 0));
                SelectObject(hdc, hPen);
                MoveToEx(hdc, xx, yi, NULL);
                LineTo(hdc, xx, yf);
                DeleteObject(hPen);
                MosW(hdc, xi, yi, xx, yf, R->Izq);
                MosW(hdc, xx, yi, xf, yf, R->Der);
            } else { // Linea Azul (Y)
                hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 255));
                SelectObject(hdc, hPen);
                MoveToEx(hdc, xi, yy, NULL);
                LineTo(hdc, xf, yy);
                DeleteObject(hPen);
                MosW(hdc, xi, yi, xf, yy, R->Izq);
                MosW(hdc, xi, yy, xf, yf, R->Der);
            }

            HBRUSH hBrush = CreateSolidBrush(RGB(0, 0, 0));
            SelectObject(hdc, hBrush);
            Ellipse(hdc, xx - 3, yy - 3, xx + 3, yy + 3);
            DeleteObject(hBrush);
        }
    }

    void DibujarEstructura(HDC hdc, Nodo *R, int x, int y, int dist) {
    if (R == NULL) return;

    char bufferPos[30];
    char bufferEje[10];

    // Formateamos la posición: (X, Y)
    sprintf(bufferPos, "(%d, %d)", R->P.x, R->P.y);
    
    // Formateamos el "peso" o indicador de eje: 1 si es X (eje 0), 0 si es Y (eje 1)
    // Según tu lógica anterior: eje 0 = X, eje 1 = Y
    if (R->eje == 0) 
        sprintf(bufferEje, "W: 1"); // Indicador para X
    else 
        sprintf(bufferEje, "W: 0"); // Indicador para Y

    // Dibujar conexiones a los hijos
    if (R->Izq != NULL) {
        MoveToEx(hdc, x, y, NULL);
        LineTo(hdc, x - dist, y + 60); // Aumentamos 60 para que no se amontone el texto
        DibujarEstructura(hdc, R->Izq, x - dist, y + 60, dist / 2);
    }
    if (R->Der != NULL) {
        MoveToEx(hdc, x, y, NULL);
        LineTo(hdc, x + dist, y + 60);
        DibujarEstructura(hdc, R->Der, x + dist, y + 60, dist / 2);
    }

    // Dibujar el nodo
    // Aumentamos un poco el radio del círculo para que quepa el texto
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, CreateSolidBrush(RGB(255, 255, 255)));
    Ellipse(hdc, x - 25, y - 20, x + 25, y + 25);
    DeleteObject(SelectObject(hdc, hOldBrush));

    // Escribir la información dentro y debajo del nodo
    SetBkMode(hdc, TRANSPARENT);
    TextOut(hdc, x - 20, y - 15, bufferPos, strlen(bufferPos)); // Muestra (X, Y)
    
    // Color azul para el peso para que resalte
    COLORREF oldColor = SetTextColor(hdc, RGB(0, 0, 255));
    TextOut(hdc, x - 15, y + 2, bufferEje, strlen(bufferEje));   // Muestra W: 1 o 0
    SetTextColor(hdc, oldColor);
}
};

// Instancia global única
A2Dtree Arbol; 
int pxi, pyi, pxf, pyf;

BOOL CALLBACK DlgMain(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_INITDIALOG:
        pxi = 20; pyi = 60; pxf = 340; pyf = 360; 
        return TRUE;

    case WM_PAINT:
    {   
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwndDlg, &ps);
        
        // Dibujamos el rectángulo del plano
        Rectangle(hdc, pxi, pyi, pxf, pyf);
        
        // Dibujamos el árbol (usando el nombre de variable global correcto)
        Arbol.MostrarW(hdc, pxi, pyi, pxf, pyf);
        Arbol.DibujarEstructura(hdc, Arbol.Raiz, 550, 60, 80);
        
        EndPaint(hwndDlg, &ps);
        return TRUE; // <--- ESTO ES VITAL
    }

    case WM_LBUTTONDOWN: {
        int xPos = GET_X_LPARAM(lParam);
        int yPos = GET_Y_LPARAM(lParam);
        if (xPos < pxf && xPos > pxi && yPos < pyf && yPos > pyi) {
            Arbol.Insertar(Punto(xPos, yPos));
            InvalidateRect(hwndDlg, NULL, TRUE);
        }
        return TRUE;
    }

    case WM_MOUSEMOVE: {
        int xPos = GET_X_LPARAM(lParam);
        int yPos = GET_Y_LPARAM(lParam);
        SetDlgItemInt(hwndDlg, EDITX, xPos, FALSE);
        SetDlgItemInt(hwndDlg, EDITY, yPos, FALSE);
        return TRUE;
    }

    case WM_CLOSE:
        EndDialog(hwndDlg, 0);
        return TRUE;
    }
    return FALSE;
}

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
    hInst = hInstance;
    InitCommonControls();
    
    // Prueba de carga
    HRSRC hRes = FindResource(hInst, MAKEINTRESOURCE(DLG_MAIN), RT_DIALOG);
    if (hRes == NULL) {
        MessageBox(NULL, "ERROR: El recurso DLG_MAIN no se encuentra en el EXE", "Error de Compilación", MB_ICONERROR);
        return 0;
    }

    return DialogBox(hInst, MAKEINTRESOURCE(DLG_MAIN), NULL, (DLGPROC)DlgMain);
}