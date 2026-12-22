/*
    ====================================================
              NETRESCUE ANALYSER — RAYLIB GUI
            Network Simulation & Diagnostics
    ====================================================

    Authors:
        Student 1: Bolbeba Hentati
        Student 2: Mohamed Yassin Krichen

    Language: C99 + Raylib
    Uses the modular core in include/ and src/
    (types.h, network.h, algorithms.h, storage.h).
*/

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "raylib.h"

#include "types.h"
#include "network.h"
#include "algorithms.h"
#include "diagnostics.h"
#include "storage.h"

#define WIN_W 1200
#define WIN_H 700
#define PANEL_X 880
#define CANVAS_H 526
#define RADIUS 26
#define LOG_LINES 6

typedef enum
{
    MODE_NONE,
    MODE_BFS,
    MODE_DIJKSTRA,
    MODE_COMPARE,
    MODE_DIAG
} Mode;

/* Palette */
#define COL_BG         (Color){248, 250, 252, 255}
#define COL_GRID       (Color){226, 232, 240, 255}
#define COL_PANEL      (Color){255, 255, 255, 255}
#define COL_BORDER     (Color){203, 213, 225, 255}
#define COL_TEXT       (Color){15, 23, 42, 255}
#define COL_MUTED      (Color){100, 116, 139, 255}
#define COL_BFS        (Color){124, 58, 237, 255}   /* violet */
#define COL_DIJKSTRA   (Color){14, 165, 233, 255}   /* cyan-blue */
#define COL_OFFLINE    (Color){220, 38, 38, 255}    /* red */
#define COL_UNREACH    (Color){234, 88, 12, 255}    /* orange */
#define COL_OK         (Color){16, 185, 129, 255}   /* emerald */
#define COL_WARN       (Color){245, 158, 11, 255}   /* amber */
#define COL_BTN        (Color){241, 245, 249, 255}
#define COL_BTN_HOVER  (Color){219, 234, 254, 255}
#define COL_BTN_ACTIVE (Color){37, 99, 235, 255}

static Network net;
static Vector2 pos[MAX_DEVICES];
static int selA = -1, selB = -1;      /* appareils selectionnes */
static int latency = 10;
static Mode mode = MODE_NONE;
static int src = -1, dst = -1;        /* extremites du chemin affiche */
static char nameBox[MAX_NAME] = "";
static int typing = 0;
static int dirty = 0;                 /* modifications non sauvegardees */
static int confirmAction = 0;         /* action attendant un 2e clic */
static char journal[LOG_LINES][120];

static const char *typeNames[] = {"Routeur", "Switch", "PC", "Serveur", "Imprim."};
static const char *typeShort[] = {"R", "SW", "PC", "SRV", "IMP"};
static const char *prefixes[]  = {"Router", "Switch", "PC", "Server", "Printer"};

static Color typeColor(int type)
{
    switch (type)
    {
        case 1:  return (Color){8, 145, 178, 255};   /* Routeur: cyan */
        case 2:  return (Color){99, 102, 241, 255};  /* Switch: indigo */
        case 3:  return (Color){16, 185, 129, 255};  /* PC: emerald */
        case 4:  return (Color){37, 99, 235, 255};   /* Serveur: blue */
        case 5:  return (Color){20, 184, 166, 255};  /* Imprimante: teal */
        default: return (Color){100, 116, 139, 255};
    }
}

static void logMsg(const char *format, ...)
{
    va_list args;
    int i;

    for (i = 0; i < LOG_LINES - 1; i++)
        strcpy(journal[i], journal[i + 1]);

    va_start(args, format);
    vsnprintf(journal[LOG_LINES - 1], sizeof(journal[0]), format, args);
    va_end(args);
}

static void clearView(void)
{
    selA = selB = src = dst = -1;
    mode = MODE_NONE;
}

static void circleLayout(void)
{
    int i;

    if (net.count <= 0)
        return;

    for (i = 0; i < net.count; i++)
    {
        float angle = 2.0f * PI * i / net.count - PI / 2.0f;

        pos[i] = (Vector2){440.0f + 290.0f * cosf(angle),
                           270.0f + 190.0f * sinf(angle)};
    }
}

static void loadDemoNetwork(void)
{
    static const Device d[7] = {
        {"Router1", 1, 1}, {"SwitchA", 2, 1}, {"SwitchB", 2, 1},
        {"SwitchC", 2, 1}, {"Server1", 4, 1}, {"PC1", 3, 1}, {"PC2", 3, 1}
    };
    static const Vector2 p[7] = {
        {440, 180}, {235, 285}, {645, 265}, {645, 410},
        {440, 465}, {295, 85},  {585, 85}
    };
    int i;

    initializeNetwork(&net);
    strcpy(net.name, "UniversityLab");
    net.count = 7;

    for (i = 0; i < 7; i++)
    {
        net.devices[i] = d[i];
        pos[i] = p[i];
    }

    setConnection(&net, 0, 1, 50);
    setConnection(&net, 1, 4, 40);
    setConnection(&net, 0, 2, 5);
    setConnection(&net, 2, 3, 10);
    setConnection(&net, 3, 4, 5);
    setConnection(&net, 0, 5, 2);
    setConnection(&net, 0, 6, 3);
    clearView();
}

/* ---------------- actions ---------------- */

static Vector2 freeSpot(void)
{
    int k, i;

    for (k = 0; k < 40; k++)
    {
        Vector2 p = {75.0f + (k % 8) * 105.0f, 85.0f + (k / 8) * 95.0f};

        for (i = 0; i < net.count; i++)
            if (CheckCollisionCircles(p, RADIUS + 15.0f, pos[i], RADIUS + 15.0f))
                break;

        if (i == net.count)
            return p;
    }

    return (Vector2){440.0f, 280.0f};
}

static void addNode(int type)
{
    Device device;
    int n = 1;

    if (net.count >= MAX_DEVICES)
    {
        logMsg("Capacite maximale atteinte (%d).", MAX_DEVICES);
        return;
    }

    if (nameBox[0] != '\0')
        strcpy(device.name, nameBox);
    else
        do
            snprintf(device.name, MAX_NAME, "%s%d", prefixes[type - 1], n++);
        while (nameExists(&net, device.name));

    if (nameExists(&net, device.name))
    {
        logMsg("Le nom %s existe deja.", device.name);
        return;
    }

    device.type = type;
    device.online = 1;
    net.devices[net.count] = device;
    pos[net.count] = freeSpot();
    net.count++;
    nameBox[0] = '\0';
    dirty = 1;
    confirmAction = 0;
    logMsg("%s ajoute.", device.name);
}

static void removeNode(int id)
{
    int i, j;

    logMsg("%s supprime.", net.devices[id].name);

    for (i = id; i < net.count - 1; i++)
    {
        net.devices[i] = net.devices[i + 1];
        pos[i] = pos[i + 1];
    }

    for (i = id; i < net.count - 1; i++)
        for (j = 0; j < net.count; j++)
            net.matrix[i][j] = net.matrix[i + 1][j];

    for (i = 0; i < net.count - 1; i++)
        for (j = id; j < net.count - 1; j++)
            net.matrix[i][j] = net.matrix[i][j + 1];

    net.count--;

    for (i = 0; i < MAX_DEVICES; i++)
        net.matrix[net.count][i] = net.matrix[i][net.count] = 0;

    clearView();
    dirty = 1;
    confirmAction = 0;
}

static PathResult currentPath(void)
{
    return mode == MODE_BFS ? bfs(&net, src, dst) : dijkstra(&net, src, dst);
}

static void reportImpact(PathResult before)
{
    PathResult after;

    if (mode != MODE_BFS && mode != MODE_DIJKSTRA && mode != MODE_COMPARE)
        return;

    after = currentPath();

    if (before.found && !after.found)
        logMsg("IMPACT : %s et %s ne communiquent plus.",
               net.devices[src].name, net.devices[dst].name);
    else if (!before.found && after.found)
        logMsg("RETABLI : nouveau chemin de %d ms.", after.latency);
    else if (before.found && before.latency != after.latency)
        logMsg("IMPACT : chemin modifie de %d ms a %d ms.",
               before.latency, after.latency);
}

static void toggleFailureFor(int a, int b)
{
    PathResult before = {0};
    int w;

    if (a < 0)
    {
        logMsg("Selectionnez un appareil ou une liaison.");
        return;
    }

    if (mode == MODE_BFS || mode == MODE_DIJKSTRA || mode == MODE_COMPARE)
        before = currentPath();

    if (b < 0)
    {
        net.devices[a].online = !net.devices[a].online;
        logMsg("%s est %s.", net.devices[a].name,
               net.devices[a].online ? "EN LIGNE" : "HORS LIGNE");
    }
    else
    {
        w = net.matrix[a][b];

        if (w == 0)
        {
            logMsg("Ces deux appareils ne sont pas relies.");
            return;
        }

        setConnection(&net, a, b, -w);
        logMsg("Cable %s - %s %s.", net.devices[a].name,
               net.devices[b].name, w > 0 ? "EN PANNE" : "repare");
    }

    dirty = 1;
    confirmAction = 0;
    reportImpact(before);
}

static void restoreAll(void)
{
    PathResult before = {0};
    int i, j;

    if (mode == MODE_BFS || mode == MODE_DIJKSTRA || mode == MODE_COMPARE)
        before = currentPath();

    for (i = 0; i < net.count; i++)
    {
        net.devices[i].online = 1;

        for (j = 0; j < net.count; j++)
            net.matrix[i][j] = abs(net.matrix[i][j]);
    }

    dirty = 1;
    confirmAction = 0;
    logMsg("Toutes les pannes sont reparees.");
    reportImpact(before);
}

static int repairRef(void)
{
    if (mode == MODE_DIAG && src >= 0 && src < net.count)
        return src;
    if (selA >= 0 && selA < net.count)
        return selA;
    return 0;
}

static int getRecommendedRepair(RepairOption *out)
{
    RepairOption options[MAX_REPAIRS];
    int ref = repairRef();
    int count;

    if (net.count < 2)
        return 0;

    count = buildRepairPlan(&net, ref, options, MAX_REPAIRS);

    if (count <= 0)
        return 0;

    *out = options[0];
    return 1;
}

static void repairRecommended(void)
{
    RepairOption opt;
    PathResult beforePath = {0};
    int ref = repairRef();
    int before, after;
    double beforeHealth, afterHealth;

    if (!getRecommendedRepair(&opt))
    {
        logMsg("Aucune panne a reparer.");
        return;
    }

    if (mode == MODE_BFS || mode == MODE_DIJKSTRA || mode == MODE_COMPARE)
        beforePath = currentPath();

    before = countReachable(&net, ref);
    beforeHealth = before * 100.0 / (net.count - 1);

    applyRepair(&net, opt);

    after = countReachable(&net, ref);
    afterHealth = after * 100.0 / (net.count - 1);

    if (!opt.isCable)
        logMsg("REPARATION #1 : %s reactive (%.1f%% -> %.1f%%).",
               net.devices[opt.a].name, beforeHealth, afterHealth);
    else
        logMsg("REPARATION #1 : cable %s-%s repare (%.1f%% -> %.1f%%).",
               net.devices[opt.a].name, net.devices[opt.b].name,
               beforeHealth, afterHealth);

    dirty = 1;
    confirmAction = 0;
    reportImpact(beforePath);
}

static int confirmed(int action)
{
    if (!dirty || confirmAction == action)
    {
        confirmAction = 0;
        return 1;
    }

    confirmAction = action;
    logMsg("Non sauvegarde : cliquez encore pour confirmer.");
    return 0;
}

/* ---------------- dessin ---------------- */

static int button(float x, float y, float w, const char *label, int enabled, int active)
{
    Rectangle r = {x, y, w, 30.0f};
    int hover = enabled && CheckCollisionPointRec(GetMousePosition(), r);
    Color bg = active ? COL_BTN_ACTIVE : (hover ? COL_BTN_HOVER : COL_BTN);
    Color fg = active ? WHITE : (enabled ? COL_TEXT : (Color){148, 163, 184, 255});
    int tw = MeasureText(label, 15);

    DrawRectangleRounded(r, 0.25f, 6, bg);
    if (!active)
        DrawRectangleLinesEx(r, 1.0f, hover ? COL_BTN_ACTIVE : COL_BORDER);
    DrawText(label, (int)(x + (w - tw) / 2.0f), (int)(y + 7.5f), 15, fg);

    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static void drawDotGrid(void)
{
    int gx, gy;

    for (gx = 24; gx < PANEL_X; gx += 32)
        for (gy = 40; gy < CANVAS_H; gy += 32)
            DrawCircle(gx, gy, 1.3f, COL_GRID);
}

static void drawDashedLine(Vector2 a, Vector2 b, float thick, Color color)
{
    Vector2 diff = {b.x - a.x, b.y - a.y};
    float len = sqrtf(diff.x * diff.x + diff.y * diff.y);
    float dash = 10.0f;
    float gap = 7.0f;
    float t;

    if (len < 1.0f)
        return;

    for (t = 0.0f; t < len; t += dash + gap)
    {
        float t2 = fminf(t + dash, len);
        Vector2 p1 = {a.x + diff.x * (t / len),  a.y + diff.y * (t / len)};
        Vector2 p2 = {a.x + diff.x * (t2 / len), a.y + diff.y * (t2 / len)};

        DrawLineEx(p1, p2, thick, color);
    }
}

static void drawPath(PathResult p, Color color, float width, float offset)
{
    int i;

    if (!p.found)
        return;

    for (i = 0; i < p.length - 1; i++)
    {
        Vector2 a = pos[p.path[i]];
        Vector2 b = pos[p.path[i + 1]];

        a.y += offset;
        b.y += offset;
        DrawLineEx(a, b, width, color);
    }
}

static void drawGraph(void)
{
    int i, j;

    drawDotGrid();

    if (mode == MODE_BFS)
        drawPath(currentPath(), Fade(COL_BFS, 0.85f), 11.0f, 0.0f);
    else if (mode == MODE_DIJKSTRA)
        drawPath(currentPath(), Fade(COL_DIJKSTRA, 0.90f), 11.0f, 0.0f);
    else if (mode == MODE_COMPARE)
    {
        drawPath(bfs(&net, src, dst), Fade(COL_BFS, 0.72f), 10.0f, -5.0f);
        drawPath(dijkstra(&net, src, dst), Fade(COL_DIJKSTRA, 0.88f), 10.0f, 5.0f);
    }

    for (i = 0; i < net.count; i++)
    {
        for (j = i + 1; j < net.count; j++)
        {
            int w = net.matrix[i][j];
            int selected = (i == selA && j == selB) || (i == selB && j == selA);
            Vector2 mid = {(pos[i].x + pos[j].x) * 0.5f, (pos[i].y + pos[j].y) * 0.5f};
            const char *text;
            int tw;

            if (w == 0)
                continue;

            if (w < 0)
                drawDashedLine(pos[i], pos[j], selected ? 4.5f : 3.0f, COL_OFFLINE);
            else
                DrawLineEx(pos[i], pos[j], selected ? 4.5f : 2.2f,
                           selected ? COL_WARN : (Color){100, 116, 139, 255});

            text = TextFormat(w < 0 ? "X %d ms" : "%d ms", abs(w));
            tw = MeasureText(text, 14);
            DrawRectangleRounded(
                (Rectangle){mid.x - tw * 0.5f - 5.0f, mid.y - 10.0f, tw + 10.0f, 20.0f},
                0.4f, 4, w < 0 ? (Color){254, 242, 242, 255} : WHITE);
            DrawRectangleLinesEx(
                (Rectangle){mid.x - tw * 0.5f - 5.0f, mid.y - 10.0f, tw + 10.0f, 20.0f},
                1.0f, w < 0 ? COL_OFFLINE : COL_BORDER);
            DrawText(text, (int)(mid.x - tw * 0.5f), (int)(mid.y - 7.0f), 14,
                     w < 0 ? COL_OFFLINE : COL_TEXT);
        }
    }

    {
        RepairOption rec;
        int hasRec = (mode == MODE_DIAG) && getRecommendedRepair(&rec);
        float pulse = 0.5f + 0.5f * sinf((float)GetTime() * 5.0f);

        if (hasRec && rec.isCable)
        {
            DrawLineEx(pos[rec.a], pos[rec.b], 8.0f + pulse * 4.0f,
                       Fade(COL_OK, 0.35f + 0.25f * pulse));
        }

        for (i = 0; i < net.count; i++)
        {
            Color fill = net.devices[i].online ? typeColor(net.devices[i].type) : COL_OFFLINE;
            const char *t = typeShort[net.devices[i].type - 1];
            const char *name = net.devices[i].name;
            int tw = MeasureText(t, 16);
            int nw = MeasureText(name, 15);
            int isRecNode = hasRec && !rec.isCable && rec.a == i;

            if (mode == MODE_DIAG && net.devices[i].online && i != src &&
                !bfs(&net, src, i).found)
                fill = COL_UNREACH;

            /* ombre legere */
            DrawCircle((int)pos[i].x + 2, (int)pos[i].y + 3, RADIUS, (Color){15, 23, 42, 35});

            /* halo pulsant pour la reparation prioritaire #1 */
            if (isRecNode)
            {
                DrawCircleV(pos[i], RADIUS + 9.0f + pulse * 5.0f,
                            Fade(COL_OK, 0.35f + 0.25f * pulse));
                DrawCircleLines((int)pos[i].x, (int)pos[i].y,
                                RADIUS + 8.0f + pulse * 4.0f, COL_OK);
            }

            /* anneau de selection */
            if (i == selA)
                DrawCircleV(pos[i], RADIUS + 6.0f, GOLD);
            else if (i == selB)
                DrawCircleV(pos[i], RADIUS + 6.0f, COL_UNREACH);
            else if (mode == MODE_DIAG && i == src)
                DrawCircleV(pos[i], RADIUS + 6.0f, COL_DIJKSTRA);

            DrawCircleV(pos[i], RADIUS, fill);
            DrawCircleLines((int)pos[i].x, (int)pos[i].y, RADIUS, WHITE);
            DrawText(t, (int)(pos[i].x - tw * 0.5f), (int)(pos[i].y - 8.0f), 16, WHITE);
            DrawText(name, (int)(pos[i].x - nw * 0.5f), (int)(pos[i].y + RADIUS + 7.0f),
                     15, COL_TEXT);

            if (isRecNode)
            {
                DrawCircle((int)(pos[i].x + RADIUS - 2.0f), (int)(pos[i].y - RADIUS + 2.0f),
                           11.0f, COL_OK);
                DrawText("#1", (int)(pos[i].x + RADIUS - 9.0f),
                         (int)(pos[i].y - RADIUS - 4.0f), 12, WHITE);
            }
        }
    }
}

static void describePath(const char *label, PathResult p, int y, Color color)
{
    char text[700];
    int i, n;
    int fontSize;

    if (!p.found)
    {
        DrawText(TextFormat("%s : aucun chemin disponible", label), 20, y, 16, COL_OFFLINE);
        return;
    }

    n = snprintf(text, sizeof(text), "%s : %d ms, %d saut(s)  |  ",
                 label, p.latency, p.length - 1);

    for (i = 0; i < p.length && n < (int)sizeof(text); i++)
        n += snprintf(text + n, sizeof(text) - n, "%s%s", i ? " > " : "",
                      net.devices[p.path[i]].name);

    fontSize = MeasureText(text, 16) > 840 ? 12 : 16;
    DrawText(text, 20, y, fontSize, color);
}

static void drawHealthBar(int x, int y, int w, int h, float pct)
{
    Color bar = pct >= 100.0f ? COL_OK : (pct >= 75.0f ? COL_WARN : COL_OFFLINE);

    DrawRectangleRounded((Rectangle){(float)x, (float)y, (float)w, (float)h},
                         0.4f, 4, (Color){226, 232, 240, 255});
    if (pct > 0.0f)
        DrawRectangleRounded(
            (Rectangle){(float)x, (float)y, w * (pct / 100.0f), (float)h},
            0.4f, 4, bar);
}

static void drawResults(void)
{
    int i, j, reach = 0, broken = 0;
    float health;

    DrawRectangle(0, CANVAS_H, PANEL_X, WIN_H - CANVAS_H, WHITE);
    DrawLine(0, CANVAS_H, PANEL_X, CANVAS_H, COL_BORDER);

    if (mode == MODE_BFS || mode == MODE_COMPARE)
        describePath("BFS", bfs(&net, src, dst), CANVAS_H + 8, COL_BFS);

    if (mode == MODE_DIJKSTRA || mode == MODE_COMPARE)
        describePath("Dijkstra", dijkstra(&net, src, dst),
                     mode == MODE_COMPARE ? CANVAS_H + 28 : CANVAS_H + 8,
                     (Color){3, 105, 161, 255});

    if (mode == MODE_COMPARE)
    {
        PathResult pb = bfs(&net, src, dst);
        PathResult pd = dijkstra(&net, src, dst);

        if (pb.found && pd.found && pd.latency < pb.latency)
        {
            int diff = pb.latency - pd.latency;
            float red = diff * 100.0f / pb.latency;

            DrawText(TextFormat("Gain Dijkstra : %d ms (-%.1f%%)", diff, red),
                     580, CANVAS_H + 46, 14, COL_OK);
        }
    }

    if (mode == MODE_DIAG && net.count > 1)
    {
        const char *status;

        for (i = 0; i < net.count; i++)
        {
            if (i != src && bfs(&net, src, i).found)
                reach++;
            for (j = i + 1; j < net.count; j++)
                if (net.matrix[i][j] < 0)
                    broken++;
        }

        health = reach * 100.0f / (net.count - 1);
        status = (health == 100.0f && broken == 0) ? "BON ETAT" :
                 (health >= 75.0f ? "AVERTISSEMENT" :
                 (health >= 50.0f ? "DEGRADE" : "CRITIQUE"));

        DrawText(TextFormat("Diagnostic depuis %s : %d/%d accessibles (%.1f%%) - %s",
                            net.devices[src].name, reach, net.count - 1, health, status),
                 20, CANVAS_H + 8, 16, COL_TEXT);
        drawHealthBar(20, CANVAS_H + 30, 260, 12, health);
        {
            RepairOption rec;

            if (getRecommendedRepair(&rec))
            {
                if (!rec.isCable)
                    DrawText(TextFormat("Priorite #1 : %s (+%d app., %.1f%% -> %.1f%%)",
                                        net.devices[rec.a].name, rec.gain, health, rec.newHealth),
                             295, CANVAS_H + 29, 13, (Color){5, 150, 105, 255});
                else
                    DrawText(TextFormat("Priorite #1 : cable %s-%s (+%d app., %.1f%% -> %.1f%%)",
                                        net.devices[rec.a].name, net.devices[rec.b].name,
                                        rec.gain, health, rec.newHealth),
                             295, CANVAS_H + 29, 13, (Color){5, 150, 105, 255});
            }
            else
            {
                DrawText(TextFormat("Cables en panne : %d  |  Rouge: hors ligne  Orange: isole",
                                    broken),
                         295, CANVAS_H + 29, 13, COL_MUTED);
            }
        }
    }

    DrawLine(16, CANVAS_H + 56, PANEL_X - 16, CANVAS_H + 56, (Color){241, 245, 249, 255});

    for (i = 0; i < LOG_LINES; i++)
        DrawText(journal[i], 20, CANVAS_H + 63 + i * 18, 15,
                 i == LOG_LINES - 1 ? COL_TEXT : COL_MUTED);
}

static void drawPanel(void)
{
    int i, two = selA >= 0 && selB >= 0;
    float x = PANEL_X + 15.0f;
    Rectangle box = {x, 112.0f, 290.0f, 28.0f};

    DrawRectangle(PANEL_X, 0, WIN_W - PANEL_X, WIN_H, COL_PANEL);
    DrawLine(PANEL_X, 0, PANEL_X, WIN_H, COL_BORDER);
    DrawText("NetRescue Analyser", (int)x, 12, 23, COL_BTN_ACTIVE);

    if (button(x, 45, 68, "Demo", 1, 0) && confirmed(1))
    {
        loadDemoNetwork();
        dirty = 0;
        logMsg("Reseau de demonstration charge.");
    }
    if (button(x + 74, 45, 68, "Vider", 1, 0) && confirmed(2))
    {
        initializeNetwork(&net);
        clearView();
        dirty = 0;
        logMsg("Nouveau reseau vide.");
    }
    if (button(x + 148, 45, 68, "Sauver", 1, 0))
    {
        if (writeNetworkFile(&net, SAVE_FILE))
        {
            dirty = 0;
            logMsg("Reseau sauvegarde dans %s.", SAVE_FILE);
        }
        else
            logMsg("Erreur de sauvegarde.");
    }
    if (button(x + 222, 45, 68, "Charger", 1, 0) && confirmed(3))
    {
        FILE *file = fopen(SAVE_FILE, "r");
        Network temp;

        if (file != NULL && readNetworkFile(file, &temp))
        {
            net = temp;
            clearView();
            circleLayout();
            dirty = 0;
            logMsg("Reseau %s charge.", net.name);
        }
        else
            logMsg("Fichier absent ou invalide.");

        if (file != NULL)
            fclose(file);
    }

    DrawText("Ajouter (nom facultatif)", (int)x, 90, 14, COL_MUTED);
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        typing = CheckCollisionPointRec(GetMousePosition(), box);
    DrawRectangleRec(box, WHITE);
    DrawRectangleLinesEx(box, typing ? 1.5f : 1.0f, typing ? COL_BTN_ACTIVE : COL_BORDER);
    DrawText(TextFormat("%s%s", nameBox, typing ? "_" : ""),
             (int)(x + 8), 118, 15, COL_TEXT);

    for (i = 0; i < 5; i++)
        if (button(x + (i % 3) * 98, 146 + (i / 3) * 36, 94, typeNames[i], 1, 0))
            addNode(i + 1);

    DrawText("Liaison (2 appareils)", (int)x, 224, 14, COL_MUTED);
    if (button(x, 244, 34, "-", 1, 0) && latency > 1)
        latency -= IsKeyDown(KEY_LEFT_SHIFT) && latency > 10 ? 10 : 1;
    DrawText(TextFormat("%d ms", latency), (int)(x + 42), 251, 16, COL_TEXT);
    if (button(x + 110, 244, 34, "+", 1, 0) && latency < MAX_LATENCY)
        latency += IsKeyDown(KEY_LEFT_SHIFT) && latency <= MAX_LATENCY - 10 ? 10 : 1;

    if (button(x + 150, 244, 140, "Relier / modif.", two, 0) && two)
    {
        setConnection(&net, selA, selB,
                      net.matrix[selA][selB] < 0 ? -latency : latency);
        dirty = 1;
        confirmAction = 0;
        logMsg("Liaison %s - %s : %d ms.", net.devices[selA].name,
               net.devices[selB].name, latency);
    }
    if (button(x, 280, 143, "Suppr. liaison", two, 0) && two)
    {
        setConnection(&net, selA, selB, 0);
        dirty = 1;
        confirmAction = 0;
        logMsg("Liaison supprimee.");
    }
    if (button(x + 147, 280, 143, "Suppr. appareil", selA >= 0 && !two, 0) &&
        selA >= 0 && !two)
        removeNode(selA);

    {
        RepairOption dummy;
        int hasFail = getRecommendedRepair(&dummy);

        DrawText("Pannes", (int)x, 324, 14, COL_MUTED);
        if (button(x, 344, 88, "Panne", selA >= 0, 0))
            toggleFailureFor(selA, selB);
        if (button(x + 93, 344, 98, "Reparer #1", hasFail, hasFail && mode == MODE_DIAG))
            repairRecommended();
        if (button(x + 196, 344, 94, "Tout", 1, 0))
            restoreAll();
    }

    DrawText("Analyse", (int)x, 388, 14, COL_MUTED);
    for (i = 0; i < 3; i++)
    {
        const char *labels[] = {"BFS", "Dijkstra", "Comparer"};
        Mode targetMode = (Mode)(MODE_BFS + i);

        if (button(x + i * 98, 408, 94, labels[i], two, mode == targetMode) && two)
        {
            src = selA;
            dst = selB;
            mode = targetMode;
        }
    }
    if (button(x, 444, 290, "Diagnostic (1 appareil)", selA >= 0,
               mode == MODE_DIAG) && selA >= 0)
    {
        src = selA;
        mode = MODE_DIAG;
    }

    /* Legende des types */
    DrawText("Types d'appareils", (int)x, 488, 13, COL_MUTED);
    for (i = 0; i < 5; i++)
    {
        float lx = x + (i % 3) * 97.0f;
        float ly = 510.0f + (i / 3) * 18.0f;

        DrawCircle((int)lx + 6, (int)ly + 6, 5.0f, typeColor(i + 1));
        DrawText(typeNames[i], (int)lx + 15, (int)ly, 12, COL_TEXT);
    }

    DrawLine((int)x, 552, (int)(x + 290), 552, COL_BORDER);
    DrawText("Clic gauche : choisir 1 ou 2\n"
             "Clic droit  : panne / reparer\n"
             "Glisser     : deplacer\n"
             "Clic vide   : deselectionner\n"
             "Maj + / -   : pas de 10 ms",
             (int)x, 562, 13, COL_MUTED);
}

/* ---------------- souris et clavier ---------------- */

static void handleInput(void)
{
    static int drag = -1;
    Vector2 m = GetMousePosition();
    int i, j, c;

    while ((c = GetCharPressed()) > 0)
    {
        int len = (int)strlen(nameBox);

        if (typing && len < MAX_NAME - 1 && c < 128 &&
            ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
             (c >= '0' && c <= '9') || c == '_' || c == '-'))
        {
            nameBox[len] = (char)c;
            nameBox[len + 1] = '\0';
        }
    }

    if (typing && IsKeyPressed(KEY_BACKSPACE) && nameBox[0] != '\0')
        nameBox[strlen(nameBox) - 1] = '\0';

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        drag = -1;

    if (drag >= 0)
    {
        if (fabsf(GetMouseDelta().x) + fabsf(GetMouseDelta().y) > 0.0f)
            pos[drag] = (Vector2){fminf(fmaxf(m.x, 40.0f), PANEL_X - 40.0f),
                                  fminf(fmaxf(m.y, 44.0f), CANVAS_H - 46.0f)};
        return;
    }

    if (m.x >= PANEL_X || m.y >= CANVAS_H)
        return;

    /* Raccourci clic droit : basculer panne / reparation */
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
    {
        for (i = 0; i < net.count; i++)
            if (CheckCollisionPointCircle(m, pos[i], RADIUS))
            {
                toggleFailureFor(i, -1);
                return;
            }

        for (i = 0; i < net.count; i++)
            for (j = i + 1; j < net.count; j++)
                if (net.matrix[i][j] != 0 &&
                    CheckCollisionPointLine(m, pos[i], pos[j], 8.0f))
                {
                    toggleFailureFor(i, j);
                    return;
                }
        return;
    }

    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return;

    for (i = 0; i < net.count; i++)
    {
        if (CheckCollisionPointCircle(m, pos[i], RADIUS))
        {
            drag = i;

            if (selA < 0 || selB >= 0)
            {
                selA = i;
                selB = -1;
            }
            else if (selA != i)
                selB = i;

            return;
        }
    }

    for (i = 0; i < net.count; i++)
    {
        for (j = i + 1; j < net.count; j++)
        {
            if (net.matrix[i][j] != 0 &&
                CheckCollisionPointLine(m, pos[i], pos[j], 8.0f))
            {
                selA = i;
                selB = j;
                latency = abs(net.matrix[i][j]);
                return;
            }
        }
    }

    selA = selB = -1;
}

int main(void)
{
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(WIN_W, WIN_H, "NetRescue Analyser — Raylib GUI");
    SetTargetFPS(60);
    loadDemoNetwork();
    logMsg("Choisissez Router1 puis Server1, et cliquez sur Comparer.");

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(COL_BG);
        handleInput();
        drawGraph();
        DrawText(TextFormat("%s%s  -  %d / %d appareils",
                            net.name, dirty ? " *" : "", net.count, MAX_DEVICES),
                 14, 12, 18, COL_MUTED);
        drawResults();
        drawPanel();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
