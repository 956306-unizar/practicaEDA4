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
    Si en c no hay ningún ítem con identificador igual al de i, añade
    el ítem i a la colección c. En caso contrario, c no cambia.
*/
template<typename T> void anadir(ColeccionITF<T> &c, const T &i);


/*
    Si en c existe algun item con identificador igual al de i, lo sustituye por i.
    En caso contrario, c no se modifica.
*/
template<typename T> void actualizar(ColeccionITF<T> &c, const T &i);


/*
    Si en c hay algún ítem con identificador(único; no repetido) igual a ident, borra ese item de c.
    En caso contrario, c se queda como está.

    NUNCA USAR UN ITERADOR YA INICIADO DESPUÉS DE BORRAR UN ELEMENTO - VOLVER A INICIAR ITERADOR
*/
template<typename T> void borrar(const string &ident, ColeccionITF<T> &c);


/*
    Devuelve verdad si y sólo si en c hay algún ítem con identificador igual a ident.
*/
template<typename T> bool esta(const string &ident, const ColeccionITF<T> &c);


/*
    Devuelve el item con el identificador igual a ident dentro de la colecciónITF c.

    CUIDADO!! La función asume que el item con identificador igual a ident existe dentro de
    la colecciónITF, por lo que solo podrá llamarse a esta función cuando tal requisito se cumpla.
*/
template<typename T> T obtenerITF(const string &ident, const ColeccionITF<T> &c);


/*
    Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
    con fecha estrictamente anterior a f, y separados entre sí por la cadena separador.
*/
template<typename T> string obsoletos(const Fecha &f, const string &separador, const ColeccionITF<T> &c);


/*
    Elimina de c todos los ítems con fecha estrictamente anterior a f.
*/
template<typename T> void purgar(const Fecha &f, ColeccionITF<T> &c);


/*
    Devuelve verdad si y sólo si en c hay algún ítem con tema igual a t.
*/
template<typename T> bool existeTema(const string &t, const ColeccionITF<T> &c);


/*
    Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
    con tema igual a t, y separados entre sí por la cadena separador.
*/
template<typename T> string delTema(const string &t, const string &separador, const ColeccionITF<T> &c);


/*
    Elimina todos los items de c que tengan como categoría a t
*/
template<typename T> void zanjarTema(const string &t, ColeccionITF<T> &c);



/*
    Devuelve verdad si y sólo si c no contiene ningun item.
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
    Si existe un elemento por visitar en c devuelve TRUE, devuelve dicho elemento por e y avanza el iterador.
    Si no, devuelve falso y e se queda como estaba.
*/
template<typename T> bool siguienteYavanza(ColeccionITF<T> &c, T &e);


// FIN INTERFAZ ==============================================================================================================

//PREDECLARACIÓN FUNCIONES AUXILIARES
template<typename T> void anadirRec(typename ColeccionITF<T>::Nodo* &raiz, const T &item, bool &anadido);

template<typename T> void borrarRec(const string &ident, typename ColeccionITF<T>::Nodo* &raiz, bool &borrado);
template<typename T> void borrarNodo(typename ColeccionITF<T>::Nodo* &raiz, bool &borrado);
template<typename T> void borrarMax(typename ColeccionITF<T>::Nodo* &raiz, T &dato);

template<typename T> T obtenerITFRec(const string &ident, const typename ColeccionITF<T>::abb &raiz);

template<typename T> void obsoletosRecPostOrden(const Fecha &f, string &ids, const string &separador, const typename ColeccionITF<T>::abb &raiz);

template<typename T> void purgarPostOrden(const Fecha &fLim, ColeccionITF<T> &c, typename ColeccionITF<T>::Nodo* &raiz);

template<typename T> void existeTemaPreOren(const string &t, const typename ColeccionITF<T>::Nodo* raiz, bool &encontrado);

template<typename T> void delTemaRec(const typename ColeccionITF<T>::Nodo* raiz, const string &t, const string &separador, string &ids);

template<typename T> void zanjarTemaRec(const string &t, typename ColeccionITF<T>::abb &raiz, int &numElementos);

// DECLARACION DEL TIPO GENERICO coleccionITF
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


    private: //declaracion de la representacion interna del tipo
       /*
        Árbol Binario de Búsqueda en memoria dinámica.
        "raiz" es un puntero apunta al primer nodo del árbol (la raíz). Si la colección está vacía apuntará a NIL.
        "nElem" lleva la cuenta de cuantos elementos hay en la colección.
        "iter" es una pila que servirá como iterador.

        "Nodo" es un contenedor para el tipo de dato T, un puntero al hijo izquierdo del nodo del árbol y otro
        a su hijo derecho. Si sus hijos son vacíos apuntarán a NIL respectivamente.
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
        Pila<abb> iter;


        //FRIEND FUNCIONES AUXILIARES
        friend void anadirRec<T>(typename ColeccionITF<T>::Nodo* &raiz, const T &item, bool &anadido);
        friend void borrarRec<T>(const string &ident, typename ColeccionITF<T>::Nodo* &raiz, bool &borrado);
        friend void borrarNodo<T>(typename ColeccionITF<T>::Nodo* &raiz, bool &borrado);
        friend void borrarMax<T>(typename ColeccionITF<T>::Nodo* &raiz, T &dato);
        friend T obtenerITFRec<T>(const string &ident, const typename ColeccionITF<T>::abb &raiz);
        friend void obsoletosRecPostOrden<T>(const Fecha &f, string &ids, const string &separador, const typename ColeccionITF<T>::abb &raiz);
        friend void purgarPostOrden<T>(const Fecha &fLim, ColeccionITF<T> &c, typename ColeccionITF<T>::Nodo* &raiz);
        friend void existeTemaPreOren<T>(const string &t, const typename ColeccionITF<T>::Nodo* raiz, bool &encontrado);
        friend void delTemaRec<T>(const typename ColeccionITF<T>::Nodo* raiz, const string &t, const string &separador, string &ids);
        friend void zanjarTemaRec<T>(const string &t, typename ColeccionITF<T>::abb &raiz, int &numElementos);

};


//IMPLEMENTACION DE LAS OPERACIONES DEL TAD GENERICO coleccionITF=============================================================================

/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Crea una colección de ITF vacía, sin ítems.
*/
template<typename T>
void crear(ColeccionITF<T> &c)
{
    c.raiz = nullptr;
    c.nElem = 0;
    crearVacia(c.iter);
}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Si en c no hay ningún ítem con identificador igual al de i, añade
    el ítem i a la colección c respetando la definición de abb. En caso contrario, c no cambia.

    Además actualizara nElem apropiadamente.
*/
template<typename T>
void anadir(ColeccionITF<T> &c, const T &i)
{
    bool anadido = false;
    anadirRec<T>(c.raiz, i, anadido);
    if(anadido){
        c.nElem++;
    }
}


/*
    Función auxiliar recursiva de anadir. Recorre (siguiendo la definición de abb) el árbol raiz en busca de una hoja
    a la cual insertarle un hijo cuyo dato sea item. Si encuentra un nodo cuyo dato tenga identificador igual al de item,
    deja de buscar y anadido queda a false. En caso contrario se insertatá correctamente y anadido quedara a true.
*/
template<typename T>
void anadirRec(typename ColeccionITF<T>::Nodo* &raiz, const T &item, bool &anadido){

    if(raiz == nullptr){    //CASO BASE -- hemos llegado al punto de inserción

        raiz = new typename ColeccionITF<T>::Nodo;  //hacemos espacio en memoria para el nodo
        raiz->dato = item;         //configuramos sus valores
        raiz->der = nullptr;
        raiz->izq = nullptr;
        anadido = true;         //para aumentar nElem

    }else{      //CASO (quizas) RECURSIVO -- hay que seguir buscando un hijo vacío donde ponderlo

        if( identificador(item) < identificador(raiz->dato) ){  //id item < id nodo actual -> hijo izq
            anadirRec<T>(raiz->izq, item, anadido);

        }else if( identificador(item) > identificador(raiz->dato) ){ //id item > id nodo actual -> hijo dcho
            anadirRec<T>(raiz->der, item, anadido);

        }else{  //id item == id nodo actual -> no añadir, eso es cosa de actualizar()
            anadido = false;    //FIN DE LA RECUSIVIDAD y devuelve falso
        }
    }

}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Busca en el ABB de c un item cuyo identificador coincida con el de i, siguiendo las comparaciones lexicográficas.
    En caso de que lo encuentre, sustituye el dato almacenado por el nodo i, sin modificar los enlaces del arbol
    ni el contador nElem. Si no encuentra el identificador, no se realizan modificaciones.
*/
template<typename T>
void actualizar(ColeccionITF<T> &c, const T &i)
{
    if (c.raiz != nullptr)
    {
        // Identificador del nodo a actualizar
        string ident = identificador(i);

        typename ColeccionITF<T>::Nodo* pAux = c.raiz;

        bool encontrado = false;

        while (pAux != nullptr && !encontrado)
        {
            if (ident < identificador(pAux->dato))
            {
                pAux = pAux->izq;
            }

            else if(ident > identificador(pAux->dato))
            {
                pAux = pAux->der;
            }

            // Caso de encontrarlo
            else
            {
                // Sustituimos el dato
                pAux->dato = i;

                encontrado = true;
            }
        }
    }
}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Si en c hay algún ítem con identificador(único; no repetido) igual a ident, borra ese item de c.
    En caso contrario, c se queda como está.

    También se encarga de actualizar nElem.

    NUNCA USAR UN ITERADOR YA INICIADO DESPUÉS DE BORRAR UN ELEMENTO
    Si el puntero al elemento X se encuentra en la pila del iterador y X se borra, el puntero en la pila
    estará apuntando a una direccion de memoria liberada, lo que es una violación de acceso si se usa.
*/
template<typename T>
void borrar(const string &ident, ColeccionITF<T> &c)
{
    bool borrado = false;
    borrarRec<T>(ident, c.raiz, borrado);
    if(borrado){
        c.nElem--;
    }
}


/*
    Función auxiliar recursiva de borrar. Recorre en preOrden el árbol "raiz" en busca de un nodo con identificador de su dato == ident.
    Si lo encuentra, borra el dato, respetando la definición de abb, y deja de buscar, dejando borrado a true. Si no lo encuentra después
    de recorrer todo el arbol, deja borrado a false;
*/
template<typename T>
void borrarRec(const string &ident, typename ColeccionITF<T>::Nodo* &raiz, bool &borrado){
    if(raiz != nullptr && !borrado){    //no hay repeticiones - en q se borre 1 PARAR

        if(ident == identificador(raiz->dato) ){ //es este elemento -- CASO BASE -- borrar
            //el comportamiento depende de que hijos tenga o no
            typename ColeccionITF<T>::abb aux;

            if(raiz->izq == nullptr){   //no tiene hijo izquierdo(hijo dcho unknown)
                //su hijo derecho será la nueva raiz sin romper la estructura de abb (si es nil también será correcto)
                aux = raiz;
                raiz = raiz->der;
                delete(aux);


            }else if(raiz->der == nullptr){ //tiene hijo izquierdo PERO NO DERECHO
                //su hijo izquierdo será la nueva raiz sin romper la estructura de abb
                aux = raiz;
                raiz = raiz->izq;
                delete(aux);

            }else{  //tiene dos hijos -> la nueva raiz será o el máximo del hijo izquierdo o el mínimo del hijo derecho para respetar el abb
                //el max del hijo izqdo - su más derecho
                borrarMax<T>(raiz->izq, raiz->dato);
            }
            borrado = true;    //para actualizar nElem en la funcion borrar()

        }else if(ident < identificador(raiz->dato) ){    //estara por el arbol izdo
            //llamada recursiva a borrar en el hijo izdo
            borrarRec<T>(ident, raiz->izq, borrado);

        }else{  //estara por el arbol dcho
            //llamada recursiva a borrar en el hijo dcho
            borrarRec<T>(ident, raiz->der,borrado);

        }
    }else{
        borrado = false;
    }
}


/*
    Función auxiliar que permite borrar un nodo de un abb respetando la definición de este en su resultado mediante reorganización de nodos.
    raiz será el puntero a nodo a borrar, y borrado reflejará el resultado de la operación.
*/
template<typename T>
void borrarNodo(typename ColeccionITF<T>::Nodo* &raiz, bool &borrado){
    //el comportamiento depende de que hijos tenga o no
            typename ColeccionITF<T>::abb aux;

            if(raiz->izq == nullptr){   //no tiene hijo izquierdo(hijo dcho unknown)
                //su hijo derecho será la nueva raiz sin romper la estructura de abb (si es nil también será correcto)
                aux = raiz;
                raiz = raiz->der;
                delete(aux);


            }else if(raiz->der == nullptr){ //tiene hijo izquierdo PERO NO DERECHO
                //su hijo izquierdo será la nueva raiz sin romper la estructura de abb
                aux = raiz;
                raiz = raiz->izq;
                delete(aux);

            }else{  //tiene dos hijos -> la nueva raiz será o el máximo del hijo izquierdo o el mínimo del hijo derecho para respetar el abb
                //el max del hijo izqdo - su más derecho
                borrarMax<T>(raiz->izq, raiz->dato);
            }
            borrado = true;    //para actualizar nElem en la funcion borrar()
}


/*
    Función auxiliar recursiva de borrarNodo.
    Raiz será inicialmente el hijo izquierdo del elemento a borrar E, y dato el dato de E.
    borrarMax encontrará el máximo del subarbol izquierdo de E, intercambiará el dato de E por el máximo del subar. izq. y borrá ese elemento.
*/
template<typename T>
void borrarMax(typename ColeccionITF<T>::Nodo* &raiz, T &dato){

    typename ColeccionITF<T>::abb aux;

    if(raiz->der == nullptr){   //CASO BASE -- si no hay hijo derecho, ya tenemos el máximo
        //la nueva raiz es el primer hijo izquierdo -> como no hay hijo dcho seguirá respetando la definicion de abb
        dato = raiz->dato;
        aux = raiz;
        raiz = raiz->izq;
        delete(aux);

    }else{  //CASO REC -- seguir buscando el máximo bajando por el derecho
        borrarMax(raiz->der, dato);
    }
}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Devuelve verdadero si existe en c algun item cuyo identificador coincida con  ident.
    Para ello, recorre el ABB desde la raiz, desplazandose al hijo izquierdo o derecho según la comparación
    de identificadores. Si encuentra el item devuelve verdadero. Si llega a un nodo vacío sin encontrarlo, devuelve falso.

*/
template<typename T>
bool esta(const string &ident, const ColeccionITF<T> &c)
{
    // Caso de tener el ABB vacío
    if (c.raiz == nullptr)
    {
        return false;
    }

    // Recorrer el arbol para ver si está
    else
    {
        typename ColeccionITF<T>::Nodo* pAux = c.raiz;

        while (pAux != nullptr)
        {
            if (ident < identificador(pAux->dato))
            {
                pAux = pAux->izq;
            }

            else if(ident > identificador(pAux->dato))
            {
                pAux = pAux->der;
            }

            else
            {
                return true;
            }
        }

        return false;
    }
}

/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Devuelve el elemento de tipo T con el id especificado en el parámetro ident que se encuentra en la colección.
    Para ello, esta función llama a una función auxiliar recursiva que trabaja con los subarboles de c y no con la colecciónITF entera.

    Como precondición el elemento de tipo T DEBERÁ existir y estar dentro de la colección, ya que la función
    recorre toda la colección, asumiendo que esto es así, hasta hallar el elemento.
*/
template<typename T>
T obtenerITF(const string &ident, const ColeccionITF<T> &c) {

    return obtenerITFRec<T>(ident, c.raiz);

}


/*
    Devuelve el ITF con id igual a ident dentro del arbol binario de búsqueda 'raiz'

    Como precondición el elemento de tipo T DEBERÁ existir y estar dentro del abb, ya que la función
    recorre todo el abb, asumiendo que esto es así, hasta hallar el elemento.
*/
template<typename T>
T obtenerITFRec(const string &ident, const typename ColeccionITF<T>::abb &raiz) {

    string idElementoActual = identificador(raiz->dato);

    // CASO BASE
    if(idElementoActual == ident) {

        return raiz->dato;

    } else if(ident < idElementoActual) {

        return obtenerITFRec<T>(ident, raiz->izq);

    } else { // ident > idElementoActual

        return obtenerITFRec<T>(ident, raiz->der);

    }

}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
    con fecha estrictamente anterior a f, y separados entre sí por la cadena separador.
    Para ello recorre toda la colección y agrega a un string, que comienza vacío (""), todos los IDs,
    de los elementos de tipo T que cumplen la condición nombrada anteriormente, separados por el parámetro separador.
*/
template<typename T>
string obsoletos(const Fecha &f, const string &separador, const ColeccionITF<T> &c) {

    string ids = "";

    obsoletosRecPostOrden<T>(f, ids, separador, c.raiz);

    return ids;

}

/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Actualiza 'ids' con los ids de los items cuya fecha sea anterior a f, separándolos con 'separador',
    recorriendo el abb 'raiz' en post-orden.
*/
template<typename T>
void obsoletosRecPostOrden(const Fecha &f, string &ids, const string &separador, const typename ColeccionITF<T>::abb &raiz) {

    if(raiz != nullptr) {

        obsoletosRecPostOrden<T>(f, ids, separador, raiz->izq);
        obsoletosRecPostOrden<T>(f, ids, separador, raiz->der);

        if(anterior(fecha(raiz->dato), f)) {

            if(ids != "") {

                ids += separador;

            }

            ids += identificador(raiz->dato);

        }

    }

}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Elimina de c todos los ítems con fecha estrictamente anterior a f.
*/
template<typename T>
void purgar(const Fecha &f, ColeccionITF<T> &c) {
    //Recorrido COMPLETO ya que están ordenados por id, no fecha y hay que encontrar todos
    purgarPostOrden<T>(f, c, c.raiz);
}


/*
    Función auxiliar recursiva de purgar. Recorre en postorden el abb raiz y borra aquellos nodos cuya fecha del dato sea anterior a fLim
*/
template<typename T>
void purgarPostOrden(const Fecha &fLim, ColeccionITF<T> &c, typename ColeccionITF<T>::Nodo* &raiz){
    //recorridoPostorden{   if(dato.fecha < fechaLim){ borrar(dato) }  }

    if(raiz != nullptr){    //CASO BASE - nodo vacío - parar
        // CASO RECURSIVO -- recorrido en POSTorden - 1)HijoIzq, 2)HijoDcho,  3)Raiz - RAIZ EL ÚLTIMO, por si hay que borrarla

        //HijoIzq
        purgarPostOrden<T>(fLim, c, raiz->izq);
        //HijoDcho
        purgarPostOrden<T>(fLim, c, raiz->der);
        //Raiz
        if( anterior(fecha(raiz->dato), fLim) ){ //si la fecha del nodo actual es anterior a la de Límite -> borrar
            bool borrado = false;
            borrarNodo<T>(raiz,borrado);
            if(borrado){
                c.nElem--;    //keep track del tamaño
            }
        }
    }
}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Devuelve verdad si y sólo si en c hay algún ítem con tema igual a t.
*/
template<typename T>
bool existeTema(const string &t, const ColeccionITF<T> &c) {
    //Recorrido COMPLETO CON STOP ya que están ordenados por id, no tema, pero cuando lo encuentre no hay propósito en buscar más
    bool encontrado = false;
    existeTemaPreOren<T>(t, c.raiz, encontrado);
    return encontrado;
}


/*
    Funcion auxiliar recursiva de existeTema. Busca en preorden un solo item en el abb raiz con tema == t, si lo encuentra en el nodo de raiz,
    para de buscar y encontrado queda a verdadero. Si no lo encuentra, seguirá recorriendo el arbol. Si no lo ha encontrado en todo el
    árbol, encontrado se quedará a falso

    La raiz(puntero a nodo) no se pasa por referencia porque se tiene que llamar mediante c.raiz en existeTema, donde c es const.
    Al ser raiz un puntero, no es grave, ya que en vez de pasar un PUNTERO a puntero a Nodo(paso por referencia) pasa un PUNTERO a Nodo.
*/
template<typename T>
void existeTemaPreOren(const string &t, const typename ColeccionITF<T>::Nodo* raiz, bool &encontrado){
    //recorridoPreorden(mientras !encontrado){   encontrado = ( dato.tema == t )  }

    if( !(raiz == nullptr || encontrado) ){    //CASO BASE - nodo vacío O ya se ha encontrado - parar
        // CASO RECURSIVO -- recorrido en preOrden: 1)Raiz, 2)HijoIzq, 3)HijoDcho
        //Raiz
        encontrado = ( t == tema(raiz->dato) ); //si el tema del nodo es el que buscamos -> encontrado
        //HijoIzq
        existeTemaPreOren<T>(t, raiz->izq, encontrado);
        //HijoDcho
        existeTemaPreOren<T>(t, raiz->der, encontrado);
    }
}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Devuelve la cadena resultante de concatenar los identificadores de todos los ítems cuyo tema sea
    igual a t, separados entre sí por la cadena separador, siguiendo un recorrido en preorden.
    Para ello inicializa una cadena vacía y llama a la función auxiliar recursiva delTemaRec, encargada
    de construir el resultado. Si no existe ningun item con el tema indicado, devuelve una cadena vacía.
*/
template<typename T>
string delTema(const string &t, const string &separador, const ColeccionITF<T> &c)
{
    string res_ids = "";

    delTemaRec<T>(c.raiz, t, separador, res_ids);

    return res_ids;
}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Función auxiliar recursiva de delTema. Recorre en preorden el ABB cuya raiz recibe como parámetro.
    Para cada nodo comprueba si su tema coincide con t. Si coincide, concatena su identificador a ids, añadiendo
    previamente separador cuando la cadena ya contiene algun identificador. La cadena ids se pasa por referencia para
    acumular el resultado durante las llamadas recursivas. La función no modifica el ABB.
*/
template<typename T>
void delTemaRec(const typename ColeccionITF<T>::Nodo* raiz, const string &t, const string &separador, string &ids)
{
    if (raiz != nullptr)
    {
        if (tema(raiz->dato) == t)
        {
            if (ids != "")
            {
                ids += separador;
            }

            ids += identificador(raiz->dato);
        }

        // Consultar hijo izquierdo
        delTemaRec<T>(raiz->izq, t, separador, ids);

        // Consultar hijo derecho
        delTemaRec<T>(raiz->der, t, separador, ids);
    }
}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Elimina de c todos los ítems i cuyo tema es igual a t. A su vez actualiza el contador de elementos.
*/
template<typename T>
void zanjarTema(const string &t, ColeccionITF<T> &c) {

    zanjarTemaRec<T>(t, c.raiz, c.nElem);

}

/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Elimina del abb 'raiz' los items que tengan como categoría a 't'.
    Cada vez que un elemento es eliminado se resta uno del contador 'numElementos'.
*/
template<typename T>
void zanjarTemaRec(const string &t, typename ColeccionITF<T>::abb &raiz, int &numElementos) {

    if(raiz != nullptr) {

        // Primero procesamos los hijos antes de determinar si el padre debe ser borrado
        zanjarTemaRec<T>(t, raiz->izq, numElementos);
        zanjarTemaRec<T>(t, raiz->der, numElementos);

        // Después de comprobar los hijos, se comprueba al padre
        if(tema(raiz->dato) == t) {
            bool borrado = false;
            borrarNodo<T>(raiz,borrado);
            if(borrado){
                numElementos--;    //keep track del tamaño
            }
            

        }

    }


}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Comprueba que la raiz del abb esté apuntando a 'nullptr'.
    Si lo está devolverá verdad, ya que significará que está vacía.
*/
template<typename T>
bool esVacia(const ColeccionITF<T> &c) {

    return c.raiz == nullptr;

}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Devuelve el número de ítems que hay en la colección c. (nElem)
*/
template<typename T>
int tamano(const ColeccionITF<T> &c)
{
    return c.nElem;
}



// --- FUNCIONES DEL ITERADOR ---


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Inicializa el iterador para recorrer los ítems de la colección c, de forma que el siguiente
    ítem a visitar sea el que tiene el identificador (lexicográficamente) menor (situación de no
    haber visitado ningún ítem).
*/
template<typename T>
void iniciarIterador(ColeccionITF<T> &c) {

    liberar(c.iter);

    typename ColeccionITF<T>::abb raizAux = c.raiz;

    while(raizAux != nullptr) {

        apilar(c.iter, raizAux);

        raizAux = raizAux->izq;

    }

}

/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Devuelve verdadero si quedan items pendientes de visitar mediante el iterador de colección c.
    Como el iterador se representa mediante una pila de punteros a nodos del ABB, comprueba si la pila
    contiene elementos. Si la pila esta vacía devuelve falso, en caso contrario devuelve verdadero.
*/
template<typename T>
bool existeSiguiente(const ColeccionITF<T> &c)
{
    return !esVacia(c.iter);
}


/*---------------------------------------------------------------------------------------------------------------------------------------------------
    Si quedan items pendientes de visitar, devuelve verdadero, proporciona el siguiente item mediante e y avanza el iterador.
    Para ello obtiene el nodo de la cima de la pila, copia su dato en e y lo desapila. Después recorre el camino izquierdo
    del subarbol derecho del nodo visitado, apilando los nodos correspondientes.
    De esta forma los items se visitan en orden lexicografico creciente de identificador. Si no quedan items
    pendientes, devuelve falso y deja e sin modificar.
*/
template<typename T>
bool siguienteYavanza(ColeccionITF<T> &c, T &e)
{
    if (existeSiguiente(c))
    {
        typename ColeccionITF<T>::abb pAux;
        bool error = false;

        // Obtiene el nodo al dato que queremos
        cima(c.iter, pAux, error);

        // Obtener el dato del nodo obtenido
        e = pAux->dato;

        // Desapilar el nodo de la pila ya obtenido
        desapilar(c.iter);

        // Comenzamos por el subarbol derecho
        pAux = pAux->der;

        // Apilar todos los nodos del camino izquierdo
        while(pAux != nullptr)
        {
            apilar(c.iter, pAux);

            pAux = pAux->izq;
        }

        return true;
    }

    else
    {
        return false;
    }
}


#endif //fin de coleccionITF.hpp