#include <WebServer.h>
#include "web.h"
#include "validation.h"
#include "budget.h"
#include "money.h"

WebServer server(80);

void mainPage()
{
    server.send(200, "text/html", R"(
    <h1> Budget gauge</h1>

    <form action="/expense" method="post">
    <input name="amount">
    <button>Add expense</button>
    </form>

        <form action="/budget" method="post">
    <input name="amount">
    <button>Set budget</button>
    </form>
    )");
}

void startWeb()
{
    server.on("/", mainPage);
    server.begin();
    server.on("/expense", HTTP_POST, addExpense);
    server.on("/budget", HTTP_POST, addBudget);
}

void handleWeb()
{
    server.handleClient();
}

void addExpense()
{
    String data = server.arg("amount");
    if (validInput(data))
    {
        spend(toBani(data));
        server.send(200, "text/plain", "Amount added: " + data);
    }
    else
    {
        server.send(400, "text/plain", "Error: use only digits");
    }
}

void addBudget()
{
    String data = server.arg("amount");
    if (validInput(data))
    {
        setBudget(toBani(data));
        server.send(200, "text/plain", "Budget set: " + data);
    }
    else
    {
        server.send(400, "text/plain", "Error: invalid number");
    }
}