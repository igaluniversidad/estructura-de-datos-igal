# estructura-de-datos-igal

Igal Shturman Poplawsky 18139
Menú que demuestra cómo funcionan dos formas distintas de organizar y ordenar datos en la memoria: un arreglo dinámico donde los elementos están juntos y se accede a ellos con corchetes, y una linked list donde los nodos están esparcidos y se conectan mediante punteros. En ambas estructuras aplicas el algoritmo Selection Sort para ordenar números aleatorios, evidenciando las diferencias prácticas de gestionar la memoria de forma manual.


¿Por qué crees que GetAt(5) en tu lista ligada es más costoso que arreglo[5] en un arreglo? Explícalo en términos de lo que la computadora tiene que hacer en cada caso. 

respuesta a pregunta: Basicamente es mas costoso porque usa mucha mas memoria ram. esto sucede ya que a diferencia de el arreglo[5] que lko que hace es directo decirle de aqui es donde esta esa informacion. lo que hace el GetAt() es que busca al primer nodo y de ahi tine que ir pasando de nodo en nodo hasta wue en cuentar el que le estas pidiendo. por consecuencia hace muchos mas pasos que directamente buscarlo en arreglo.