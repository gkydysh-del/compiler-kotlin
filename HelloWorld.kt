fun sum(a: Int, b: Int): Int {
    return a + b
}

fun main() {
    var x = 0
    for (i in 1..3) {
        x = sum(x, i)
        println(x)
    }
    println("Hello, World!")
}