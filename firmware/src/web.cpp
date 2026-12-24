#include <WebServer.h>
#include "web.h"
#include "validation.h"
#include "budget.h"
#include "money.h"

WebServer server(80);

void mainPage()
{
    String page = R"(<h1> Budget gauge</h1><p>Remaining: )";
    page += toLei(getRemaining());
    page += R"( lei</p><p>Budget: )" + toLei(getBudget());
    page += R"( lei</p>
    <form action="/expense" method="post"><input name="amount"><button>Add expense</button></form>
    <form action="/budget" method="post"><input name="amount"><button>Set budget</button></form>
    )";
    server.send(200, "text/html", page);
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