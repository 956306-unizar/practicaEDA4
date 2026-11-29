/*
 * =================================
 * AUTORES DEL CÓDIGO Y SUS NIPS
 * =================================
 * Arián Lajara Bueno   - 798618
 * Abel Martínez Zárate - 956306
 * David Maza Luengo    - 956269
 * =================================
 */

#ifndef COLECCIONITF_HPP
#define COLECCIONITF_HPP

#include "fecha.hpp"
#include "pila_v3.hpp"
#include <string>
using namespace std;

// PREDECLARACION DEL TAD GENERICO coleccionITF--------------------------------------------------------------------------

//usa booleanos, naturales, cadenas, fechas

/* 
   Los valores del TAD coleccionITF representan una colleción de Items Temáticos Fechados (T),
   con identificadores no repetidos, guardando estos en la agrupación de forma ordenada lexicográficamente.
   Además cuenta con un iterador para recorrer en orden la colección. 
   
   Los Items Temáticos Fechados T necesitan de las siguientes operaciones:
    -identificador: devuelve un string con el identificador del item
        string identificador(const T &i);

    -tema: devuelve una cadena con el tema del Item
        string tema(const T &i);

    -fecha: devuelve un tipo fecha asociada al Item
        Fecha fecha(const T &i);
*/
template<typename T> struct ColeccionITF;

//operaciones--------------------------------------------------------------------------------------

/*
    Crea una colección de ITF vacía, sin ítems.
*/
template<typename T> void crear(ColeccionITF<T> &c);
 

/*
    Si en c no hay ningún ítem con identificador igual al de i, devuelve una colección igual a la
    resultante de añadir el ítem i a la colección c. En caso contrario, devuelve una colección igual a c.
*/
template<typename T> void anadir(ColeccionITF<T> &c, const T &i);


/*
    Si en c no hay ningún ítem con identificador igual al de i, devuelve una colección igual a c. En
    caso contrario, devuelve una colección igual a la resultante de sustituir en c el ítem que tenía
    identificador igual al de i, por el ítem i.
*/
template<typename T> void actualizar(ColeccionITF<T> &c, const T &i);


/*
    Si en c hay algún ítem con identificador igual a ident, devuelve una colección igual a la
    resultante de borrar ese ítem de la colección c. En caso contrario, devuelve una colección igual a c.
*/
template<typename T> void borrar(const string &ident, ColeccionITF<T> &c);


/*
    Devuelve verdad si y sólo si en c hay algún ítem con identificador igual a ident.
*/
template<typename T> bool esta(const string &ident, const ColeccionITF<T> &c);


/*
    Si en c hay algún ítem con identificador igual a ident, devuelve dicho ítem.
    PARCIAL: operación no definida si en c no hay ningún ítem con identificador igual a ident.
*/
template<typename T> T obtenerITF(const string &ident, const ColeccionITF<T> &c);


/*
    Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
    con fecha estrictamente anterior a f, y separados entre sí por la cadena separador.
*/
template<typename T> string obsoletos(const Fecha &f, const string &separador, const ColeccionITF<T> &c);
 

/*
    Devuelve una colección igual a la resultante de eliminar de c todos los ítems con fecha
    estrictamente anterior a f.
*/
template<typename T> void purgar(const Fecha &f, ColeccionITF<T> &c);


/*
    Devuelve verdad si y sólo si en c hay algún ítem i con tema igual a t.
*/
template<typename T> bool existeTema(const string &t, const ColeccionITF<T> &c);


/*
    Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
    con tema igual a t, y separados entre sí por la cadena separador.
*/
template<typename T> string delTema(const string &t, const string &separador, const ColeccionITF<T> &c);


/*
    Devuelve una colección igual a la resultante de eliminar de c todos los ítems i cuyo tema es igual a t.
*/
template<typename T> void zanjarTema(const string &t, ColeccionITF<T> &c);



/*
    Devuelve verdad si y sólo si c no contiene ningún ítem.
*/
template<typename T> bool esVacia(const ColeccionITF<T> &c);


/*
    Devuelve el número de ítems que hay en la colección c.
*/
template<typename T> int tamano(const ColeccionITF<T> &c);


//OPERACIONES DEL ITERADOR-----------------------------------------------------------
/*
Las siguientes operaciones constituyen un iterador que permite visitar los elementos de la
colección de forma que siempre se visiten antes los elementos con identificador anterior (i.e.
lexicográficamente menor) a los que se visitarán más tarde:
*/

/*
    Inicializa el iterador para recorrer los ítems de la colección c, de forma que el siguiente
    ítem a visitar sea el que tiene el identificador (lexicográficamente) menor (situación de no
    haber visitado ningún ítem).
*/
template<typename T> void iniciarIterador(ColeccionITF<T> &c);


/*
    Devuelve verdad si queda algún ítem por visitar con el iterador de la colección c, devuelve
    falso si ya se ha visitado el último ítem.
*/
template<typename T> bool existeSiguiente(const ColeccionITF<T> &c);


/*
parcial siguiente: colecciónITF c  ITF
{Devuelve el siguiente ítem a visitar con el iterador de la colección c.
Parcial: la operación no está definida si no quedan ítems por visitar (no existeSiguiente?(c)).}

parcial avanza: colecciónITF c  colecciónITF
{Prepara el iterador de la colección c para que se pueda visitar el siguiente ítem, entendiendo
por siguiente aquel ítem con (lexicográficamente) menor identificador de los todavía no
visitados.
Parcial: la operación no está definida si no quedan ítems por visitar (no existeSiguiente?(c)).}

COMBINADAS de manera NO PARCIAL en "siguienteYavanza".
*/

/*
    Si existe un elemento por visitar en c devuelve TRUE, devuelve dicho elemento por e y avanza el iterador.
    Si no, devuelve falso.
*/
template<typename T> bool siguienteYavanza(ColeccionITF<T> &c, T &e);


// FIN predeclaracion del TAD GENERICO coleccionITF (Fin INTERFAZ)============================================================================

//PREDECLARAR FUNCIONES AUXILIARES AQUI!!!!!!!!


// DECLARACION DEL TAD GENERICO coleccionITF
template<typename T> struct ColeccionITF{

    friend void crear<T>(ColeccionITF<T> &c);
    friend void anadir<T>(ColeccionITF<T> &c, const T &i);
    friend void actualizar<T>(ColeccionITF<T> &c, const T &i);
    friend void borrar<T>(const string &ident, ColeccionITF<T> &c);
    friend bool esta<T>(const string &ident, const ColeccionITF<T> &c);
    friend T obtenerITF<T>(const string &ident, const ColeccionITF<T> &c);
    friend string obsoletos<T>(const Fecha &f, const string &separador, const ColeccionITF<T> &c);
    friend void purgar<T>(const Fecha &f, ColeccionITF<T> &c);
    friend bool existeTema<T>(const string &t, const ColeccionITF<T> &c);
    friend string delTema<T>(const string &t, const string &separador, const ColeccionITF<T> &c);
    friend void zanjarTema<T>(const string &t, ColeccionITF<T> &c);
    friend bool esVacia<T>(const ColeccionITF<T> &c);
    friend int tamano<T>(const ColeccionITF<T> &c);

    friend void iniciarIterador<T>(ColeccionITF<T> &c);
    friend bool existeSiguiente<T>(const ColeccionITF<T> &c);
    friend bool siguienteYavanza<T>(ColeccionITF<T> &c, T &e);

    //FRIEND FUNCIONES AUXILIARES!!!!!!!!


    private: //declaracion de la representacion interna del tipo
       /*
        Lista enlazada en memoria dinámica.
        "primero" es un puntero apunta al primer nodo de la lista. Si la colección está vacía apuntará a NIL.
        "nElem" lleva la cuenta de cuantos elementos hay en la colección.
        "iter" es un puntero que servirá como iterador ÚNICAMENTE para las operaciones de este.

        "Nodo" es un contenedor para el tipo de dato T y un puntero sig que apunte al siguiente Nodo de la lista. Si
        no hay más elementos, sig apuntará a NIL.
        */
       //llamar a nodos asi: typename ColeccionITF<T>::Nodo
        struct Nodo{
            T dato;
            Nodo* izq;
            Nodo* der;
        };
        
        typedef Nodo* abb;  //tipo PUNTERO A NODO es lo mismo que tipo ABB

        abb raiz;
        int nElem;
        
        //CAMPOS ITERADOR
        Pila iter;
};


//IMPLEMENTACION DE LAS OPERACIONES DEL TAD GENERICO coleccionITF=============================================================================

/*
    Crea una colección de ITF vacía, sin ítems.
*/
template<typename T>
void crear(ColeccionITF<T> &c)
{
    c.raiz = nullptr;
    c.nElem = 0;
    c.iter = nullptr;
}


/*
    Si en c no hay ningún ítem con identificador igual al de i, catualiza c a una colección igual a la
    resultante de añadir (oredenadamente) el ítem i a la colección c inicial.
    En caso contrario, devuelve una colección igual a c.
    Además actualizara nElem apropiadamente.
*/
template<typename T> 
void anadir(ColeccionITF<T> &c, const T &i)
{    
    /*
    string ident = identificador(i);

    // Si es lista vacia o el primero es mayor, INSERCION AL PRINCIPIO
    //IMPORTANTE! EVAL. CORTOCIRCUITADA: si c.primero == nullptr no evaluará c.primero->dato con lo que no hara accesos indebidos
    if (c.primero == nullptr || identificador(c.primero->dato) > ident)
    {
        c.nElem++;
        typename ColeccionITF<T>::Nodo* nuevoElem = new typename ColeccionITF<T>::Nodo;
        nuevoElem->dato = i;
        nuevoElem->sig = c.primero;
        c.primero = nuevoElem;   
    }
    
    // En este caso estaremos ante una lista NO vacía y una lista donde no vamos a insertar al inicio. 
    else if (identificador(c.primero->dato) < ident)
    {
        // Se necesitan dos punteros oruga, para saber la direccion de ambos elementos adyacentes al que vayamos a insertar.
        // (Al ser enlazada unidireccional no podemos ir hacia atrás)
        typename ColeccionITF<T>::Nodo* pAux = c.primero;
        typename ColeccionITF<T>::Nodo* pSig = pAux->sig;

        // Terminaremos cuando pSig sea nullptr (insertar al final) ó cuando encontremos la posición exacta donde insertar (por el medio)
        while (pSig != nullptr && identificador(pSig->dato) < ident)
        { 
            pAux = pSig;
            pSig = pAux->sig;
        }

        // Insertamos si hemos llegado al final ó si el identificador no existe
        if (pSig == nullptr || identificador(pSig->dato) != ident)
        {
            c.nElem++;
            typename ColeccionITF<T>::Nodo* nuevoElem = new typename ColeccionITF<T>::Nodo;
            nuevoElem->dato = i;
            nuevoElem->sig = pSig;
            pAux->sig = nuevoElem;
        }
    }
    */
}


/*
    Busca si existe un dato de tipo T, en los nodos que almacena la coleccionITF, que tenga el mismo identificador que el dato de tipo T
    proporcionado (i). De ser así, el dato que ya se encuentra en la coleccionITF se actualizará con el del parámetro i.
    Al solo cambiarse el valor de la variable "dato" dentro del nodo que se encuentra en dicha posición, no hará falta hacer más cambios
    en ninguna otra parte.
*/
template<typename T> 
void actualizar(ColeccionITF<T> &c, const T &i) {
    /*
    // Cualquier caso posible menos el de lista vacía que nos quedaremos igual
    if(c.primero != nullptr) {

        string identificadorDelNuevoDato = identificador(i);

        // Creamos un puntero al primer nodo para comenzar el recorrido de busqueda
        typename ColeccionITF<T>::Nodo* pAux = c.primero;

        while (pAux->sig != nullptr && identificador(pAux->dato) < identificadorDelNuevoDato)
        {
            pAux = pAux->sig;
        }

        if (identificador(pAux->dato) == identificadorDelNuevoDato)
        {
            pAux->dato = i;
        }
    }
    */
}


/*
    Si en c hay algún ítem con identificador igual a ident, actualiza la collecion c a una coleccion igual
    pero sin ese ítem. En caso contrario, c se queda como está.

    También se encarga de actualizar nElem y resuelve posibles casos conflictivos con el iterador
    Ejemplo: [   si ">X<" es el iterador: (1 >2< 3 4 5 6) y borramos el 2 --> (1 >3< 4 5 6)   ]
*/
template<typename T> 
void borrar(const string &ident, ColeccionITF<T> &c)
{      
    borrarRec(ident, c.raiz);

    /*  ESTO VA EN BORRARREC

    typename ColeccionITF<T>::abb aux = c.raiz
    if(c.raiz != nullptr){
        
        if(ident == aux->dato){ //es este elemento -- CASO BASE
            //el comportamiento depende de que hijos tenga o no

        }else if(ident < aux->dato){    //estara por el arbol izdo
            //llamada recursiva a borrar en el hijo dcho
            borrarRec(ident, c.raiz->der)

        }else{  //estara por el arbol dcho
            //llamada recursiva a borrar en el hijo dcho
        }
    }
    */
}

template<typename T>
void borrarRec(const string &ident, typename ColeccionITF<T>::abb &raiz){
    if(c.raiz != nullptr){
        
        if(ident == raiz->dato){ //es este elemento -- CASO BASE
            //el comportamiento depende de que hijos tenga o no

        }else if(ident < raiz->dato){    //estara por el arbol izdo
            //llamada recursiva a borrar en el hijo dcho
            borrarRec(ident, raiz->der);

        }else{  //estara por el arbol dcho
            //llamada recursiva a borrar en el hijo dcho
        }
    }
}


/*
    Devuelve verdad si y sólo si en c hay algún ítem con identificador igual al parámetro ident.
    Para ello, recorre toda la colección hasta encontrar el elemento, donde no buscará más y se saldrá,
    o hasta que llegue al fin de la colección, significando que no encontró el elemento en la colección.
*/
template<typename T>
bool esta(const string &ident, const ColeccionITF<T> &c) {

    /*
    bool estaEnColeccion = false;

    bool busquedaAunValida = true;

    if(c.primero != nullptr){

        typename ColeccionITF<T>::Nodo* pAux = c.primero;
        string identificadorActual;

        while(pAux != nullptr && !estaEnColeccion && busquedaAunValida) {

            identificadorActual = identificador(pAux->dato);

            if(ident < identificadorActual) {

                busquedaAunValida = false;

            } else if(ident == identificadorActual) {

                estaEnColeccion = true;

            } else {

                pAux = pAux->sig;

            }

        }

    }

    return estaEnColeccion;
    */

}

/*
    Devuelve el elemento de tipo T con el id especificado en el parámetro ident que se encuentra en la colección.
    Como precondición el elemento de tipo T DEBERÁ existir y estar dentro de la colección, ya que la función
    recorre toda la colección, asumiendo que esto es así, hasta hallar el elemento.
*/
template<typename T>
T obtenerITF(const string &ident, const ColeccionITF<T> &c) {

    return obtenerITFRec(ident, c.raiz);

    /*
    typename ColeccionITF<T>::Nodo* pAux = c.primero;

    bool encontrado = false;

    while(!encontrado) {

        if(identificador(pAux->dato) == ident) {

            encontrado = true;

        } else {

            pAux = pAux->sig;

        }

    }

    T itfObtenido = pAux->dato;

    return itfObtenido;
    */
    
}

template<typename T>
T obtenerITFRec(const string &ident, const typename ColeccionITF<T>::abb &raiz) {

    string idElementoActual = identificador(raiz->dato);

    // CASO BASE
    if(idElementoActual == ident) {

        return raiz->dato;

    } else if(ident < idElementoActual) {

        return obtenerITFRec(ident, raiz->izq);

    } else { // ident > idElementoActual

        return obtenerITFRec(ident, raiz->der);

    }

}


/*
    Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
    con fecha estrictamente anterior a f, y separados entre sí por la cadena separador.
    Para ello recorre toda la colección y agrega a un string, que comienza vacío (""), todos los IDs,
    de los elementos de tipo T que cumplen la condición nombrada anteriormente, separados por el parámetro separador.
*/
template<typename T>
string obsoletos(const Fecha &f, const string &separador, const ColeccionITF<T> &c) {

    return obsoletosRec(const Fecha &f, "", const string &separador, const typename ColeccionITF<T>::abb &raiz);

    /*
    string ids = "";

    if(c.primero != nullptr) {

        typename ColeccionITF<T>::Nodo* pAux = c.primero;

        while(pAux != nullptr) {

            if(anterior(fecha(pAux->dato), f)) {

                if(ids != "") {

                    ids += separador;

                }

                ids += identificador(pAux->dato);
            }
            
            pAux = pAux->sig;
        }

    }

    return ids;
    */

}

// Esta función recursiva hace un recorrido pre-orden
obsoletosRec(const Fecha &f, string &ids, const string &separador, const typename ColeccionITF<T>::abb &raiz) {

    if(raiz != nullptr) {

        if(anterior(fecha(raiz->dato), f)) {

            if(ids != "") {

                ids += separador;

            }

            ids += identificador(raiz->dato);

        }

        obsoletosRec(f, ids, separador, raiz->izq);
        obsoletosRec(f, ids, separador, raiz->der);

    }

    return ids;

}
 

/*
    Devuelve una colección igual a la resultante de eliminar de c todos los ítems con fecha
    estrictamente anterior a f.
*/
template<typename T>
void purgar(const Fecha &f, ColeccionITF<T> &c) {
    /*
    if(c.primero != nullptr) {

        typename ColeccionITF<T>::Nodo* pAnt = nullptr;
        typename ColeccionITF<T>::Nodo* pAux = c.primero;

        typename ColeccionITF<T>::Nodo* pDeleter;

        while(pAux != nullptr) {

            if(anterior(fecha(pAux->dato), f)) {

                if(pAux == c.primero) {

                    c.primero = c.primero->sig;

                } else {

                    pAnt->sig = pAux->sig;

                }

                pDeleter = pAux;
                pAux = pAux->sig;

                if(c.iter == pDeleter) {

                    c.iter = pAux;

                }

                delete(pDeleter);
                c.nElem--;

            } else {

                pAnt = pAux;
                pAux = pAux->sig;

            }

        }

    }
    */

}

/*
    Devuelve verdad si y sólo si en c hay algún ítem i con tema igual a t.
*/
template<typename T>
bool existeTema(const string &t, const ColeccionITF<T> &c) {
    /*
    bool existe = false;

    typename ColeccionITF<T>::Nodo* pAux = c.primero;

    while(pAux != nullptr && !existe) {

        if(tema(pAux->dato) == t) {
            existe = true;

        } else {

            pAux = pAux->sig;

        }

    }

    return existe;
    */
}


/*
    Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
    con tema igual a t, y separados entre sí por la cadena separador.
*/
template<typename T>
string delTema(const string &t, const string &separador, const ColeccionITF<T> &c) {
    /*
    string ids = "";

    // Si la coleccion está vacía se devuelve una cadena vacía directamente.
    if(c.primero != nullptr) {

        typename ColeccionITF<T>::Nodo* pAux = c.primero;

        while(pAux != nullptr) {

            if(tema(pAux->dato) == t) {

                if(ids != "") {

                    ids += separador;

                }

                ids += identificador(pAux->dato);

            }

            pAux = pAux->sig;

        }

    }

    return ids;
    */

}


/*
    Devuelve una colección igual a la resultante de eliminar de c todos los ítems i cuyo tema es igual a t.
*/
template<typename T>
void zanjarTema(const string &t, ColeccionITF<T> &c) {

    zanjarTemaRec(const string &t, const typename ColeccionITF<T>::abb &raiz);

    /*
    if(c.primero != nullptr) {

        typename ColeccionITF<T>::Nodo* pAnt = nullptr;
        typename ColeccionITF<T>::Nodo* pAux = c.primero;

        typename ColeccionITF<T>::Nodo* pDeleter;

        while(pAux != nullptr) {

            if(tema(pAux->dato) == t) {

                if(pAux == c.primero) {

                    c.primero = c.primero->sig;

                } else {

                    pAnt->sig = pAux->sig;

                }

                pDeleter = pAux;
                pAux = pAux->sig;

                if(c.iter == pDeleter) {

                    c.iter = pAux;

                }

                delete(pDeleter);
                c.nElem--;

            } else {

                pAnt = pAux;
                pAux = pAux->sig;

            }

        }

    }
    */

}

zanjarTemaRec(const string &t, const typename ColeccionITF<T>::abb &raiz) {

    if(raiz != nullptr) {

        if(tema(raiz->dato) == t) {

            #warning Falta implementar el borrar el elemento dentro de zanjarTemaRec
            // Borrar el elemento

        }

        zanjarTemaRec(t, raiz->izq);
        zanjarTemaRec(t, raiz->der);

    }

}


/*
    Devuelve verdad si y sólo si c no contiene ningún ítem.
*/
template<typename T>
bool esVacia(const ColeccionITF<T> &c) {

    return c.raiz == nullptr;

    //return c.nElem == 0;

}


/*
    Devuelve el número de ítems que hay en la colección c.
*/
template<typename T>
int tamano(const ColeccionITF<T> &c) {

    //return c.nElem;

}



// --- FUNCIONES DEL ITERADOR ---


/*
    Inicializa el iterador para recorrer los ítems de la colección c, de forma que el siguiente
    ítem a visitar sea el que tiene el identificador (lexicográficamente) menor (situación de no
    haber visitado ningún ítem).
*/
template<typename T>
void iniciarIterador(ColeccionITF<T> &c){

    //c.iter = c.primero;
}


/*
    Devuelve verdad si queda algún ítem por visitar con el iterador de la colección c (si el iterador no está apuntando a NIL),
    devuelve falso si ya se ha visitado el último ítem.
*/
template<typename T>
bool existeSiguiente(const ColeccionITF<T> &c){

    //return (c.iter != nullptr);
}


/*
    Si existe un elemento por visitar en c devuelve TRUE, devuelve dicho elemento por e y avanza el iterador.
    Si no, devuelve falso.
*/
template<typename T>
bool siguienteYavanza(ColeccionITF<T> &c, T &e){
    /*
    if(existeSiguiente(c)){ //(si no apunta a NIL)

        e = c.iter->dato;
        c.iter = c.iter->sig;
        return true;

    }else{
        return false;
    }
    s*/
}


#endif //fin de coleccionITF.hpp