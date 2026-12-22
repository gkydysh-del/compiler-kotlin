package demo

val PI: Double = 3.0
var counter = 0

class Person(val name: String, var age: Int, nick: String?) {
    val tag = nick
    fun greet(greeting: String): String {
        val msg = greeting
        return msg
    }
    fun birthday() {
        age = age + 1
        helper()
    }
    fun helper() {
    }
}

interface Shape {
    fun area(): Double
}

object Logger {
    fun log(m: String) {
        println(m)
    }
}

fun add(a: Int, b: Int): Int {
    val sum = a + b
    return sum
}

fun add(a: Double, b: Double): Double {
    return a + b
}

fun main() {
    val x: Int = 5
    var y = add(x, 2)
    for (i in 1..10) {
        val sq = i * i
        y = y + sq
    }
    try {
        var z = 3
        val t = 1
    } catch (e: Exception) {
        println(e)
    }
    later()
}

fun later() {
    val w = 1
    val q = w
}