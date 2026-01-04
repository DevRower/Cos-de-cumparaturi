#include <stdio.h>
#include <stdlib.h>
struct elemente
{
    int id_produs;
    int cant_produs;
    float pret_produs;
    struct elemente *urm;
};
typedef struct elemente ELEM;
void inserez_inainte (ELEM * n, ELEM * nou);
ELEM* creare_cos(ELEM* cap);
void inserare_cos(ELEM* cap,ELEM *cap2);
void eliminare_cos(ELEM** cap);
void editare_cos(ELEM* cap,ELEM** cap2);
int main()
{
    ELEM *cap,*p,*q;
    p=(ELEM*)malloc(sizeof(ELEM));
    if(p == NULL)
    {
        printf("malloc failed");
        return 1;
    }
    printf("Cate produse sunt in magazin :\n");
    int n,i;
    scanf("%d",&n);
    if(n <= 0)
    {
        printf("Magazinul este inchis\n");
        exit(1);
    }
    printf("Id-ul produsului 1 este :\n");
    scanf("%d",&p->id_produs);
    printf("Cantitatea produsului 1 este :\n");
    scanf("%d",&p->cant_produs);
    printf("Pretul produsului 1 este :\n");
    scanf("%f",&p->pret_produs);
    p->urm = NULL;
    cap=p;
    for(i=2; i<=n; i++)
    {
        q=(ELEM*)malloc(sizeof(ELEM));
        if(q == NULL)
        {
            printf("malloc failed");
            return 1;
        }
        printf("Id-ul produsului %d este :\n",i);
        scanf("%d",&q->id_produs);
        printf("Cantitatea produsului %d este :\n",i);
        scanf("%d",&q->cant_produs);
        printf("Pretul produsului %d este :\n",i);
        scanf("%f",&q->pret_produs);
        q->urm = NULL;
        p->urm = q;
        p = q;
    }
    ELEM* cap2 = creare_cos(cap);
    editare_cos(cap, &cap2);
    float pret_total = 0;
    printf("** Produsele valabile in magazin sunt : **\n\n");
    for(p = cap, i = 1; p != NULL; p = p->urm, i++)
    {
        printf("Valoarile produsului %d sunt :\n",i);
        printf("Id : %d\n",p->id_produs);
        printf("Cantitate : %d\n",p->cant_produs);
        printf("Pret : %f\n\n",p->pret_produs);
    }
    printf("** Produsele din cos pentru fiecare id sunt : **\n\n");
    for(p = cap2, i = 1; p != NULL; p = p->urm, i++)
    {
        printf("Valoarile produsului %d sunt :\n",i);
        printf("Id : %d\n",p->id_produs);
        printf("Cantitate : %d\n",p->cant_produs);
        printf("Pret total produs: %f\n\n",p->pret_produs);
        pret_total+=p->pret_produs;
    }
    printf("Pretul total cosului de cumparaturi este %f\n",pret_total);
    for(p = cap; p != NULL; p = q)
    {
        q = p->urm;
        free(p);
    }
    for(p = cap2; p != NULL; p = q)
    {
        q = p->urm;
        free(p);
    }
    return 0;
}
void inserez_inainte (ELEM * n, ELEM * nou)
{
    ELEM t;
    t = *nou;
    *nou = *n;
    *n = t;
    n->urm = nou;
    return;
}
void elimina_succesor (ELEM * n)
{
    ELEM * t;
    t = n->urm;
    n->urm = t->urm;
    free(t);
    return;
}
ELEM* creare_cos(ELEM *cap)
{
    ELEM *cap2,*p2,*q2,*p;
    p2 = (ELEM*)malloc(sizeof(ELEM));
    if(p2 == NULL)
    {
        printf("malloc failed");
        exit(1);
    }
    printf("Id : %d\n",cap->id_produs);
    printf("Pret : %f\n",cap->pret_produs);
    printf("Ce cantitate doriti sa cumparati :\n");
    scanf("%d",&p2->cant_produs);
    if(p2->cant_produs > cap->cant_produs)
    {
        printf("Ai ales o cantitate peste stock-ul magazinului\nCantitatea se va reduce la maximul valabil\n");
        p2->cant_produs = cap->cant_produs;
    }
    p2->id_produs = cap->id_produs;
    p2->pret_produs = p2->cant_produs*cap->pret_produs;
    p2->urm = NULL;
    cap2 = p2;
    printf("\n");
    int ok=0;
    for(p = cap->urm; p != NULL; p = p->urm)
    {
        if(ok == 0)
        {
            q2=(ELEM*)malloc(sizeof(ELEM));
            if(q2 == NULL)
            {
                printf("malloc failed");
                exit(1);
            }
        }
        ok = 0;
        printf("Id : %d\n",p->id_produs);
        printf("Pret : %f\n",p->pret_produs);
        printf("Ce cantitate doriti sa cumparati :\n");
        scanf("%d",&q2->cant_produs);
        if(q2->cant_produs == 0)
        {
            ok=1;
            continue;
        }
        if(q2->cant_produs > p->cant_produs)
        {
            printf("Ai ales o cantitate peste stock-ul magazinului\nCantitatea se va reduce la maximul valabil\n");
            q2->cant_produs = p->cant_produs;
        }
        q2->id_produs = p->id_produs;
        q2->pret_produs = q2->cant_produs*p->pret_produs;
        q2->urm = NULL;
        p2->urm = q2;
        p2 = q2;
        printf("\n");
    }
    if(cap2->cant_produs == 0)
    {
        ELEM* t= cap2;
        cap2 = cap2->urm;
        free(t);
    }
    return cap2;
}
void inserare_cos(ELEM* cap,ELEM *cap2)
{
    ELEM *p,*p2,*q;
    int id,ok=0;
    printf("Ce produs doriti sa adaugati?(introduce id)\n");
    scanf("%d",&id);
    for(p = cap; p != NULL; p = p->urm)
        for(p2 = cap2; p2 != NULL; p2 = p2->urm)
        {
            if(p->id_produs == id && p2->id_produs > id)
            {
                q = (ELEM*)malloc(sizeof(ELEM));
                if(q == NULL)
                {
                    printf("malloc failed");
                    exit(1);
                }
                ok = 1;
                q->id_produs = p->id_produs;
                printf("Ce cantitate doriti?");
                scanf("%d",&q->cant_produs);
                if(q->cant_produs > p->cant_produs)
                {
                    printf("Ai ales o cantitate peste stock-ul magazinului\nCantitatea se va reduce la maximul valabil\n");
                    q->cant_produs = p->cant_produs;
                }
                q->pret_produs = q->cant_produs * p->pret_produs;
                inserez_inainte(p2,q);
                break;
            }
            else if(p->id_produs == id && p2->id_produs < id && p2->urm == NULL)
            {
                q = (ELEM*)malloc(sizeof(ELEM));
                if(q == NULL)
                {
                    printf("malloc failed");
                    return 1;
                }
                ok = 1;
                q->id_produs = p->id_produs;
                printf("Ce cantitate doriti?");
                scanf("%d",&q->cant_produs);
                if(q->cant_produs > p->cant_produs)
                {
                    printf("Ai ales o cantitate peste stock-ul magazinului\nCantitatea se va reduce la maximul valabil\n");
                    q->cant_produs = p->cant_produs;
                }
                q->pret_produs = q->cant_produs * p->pret_produs;
                p2->urm = q;
                q->urm = NULL;
            }
        }
    if(ok == 0) printf("Produsul nu exista in magazin\n");
}
void eliminare_cos(ELEM **cap)
{
    ELEM *p,*q;
    int id,ok = 0;
    printf("Ce produs doriti sa eliminati?(introduce id)");
    scanf("%d",&id);
    if((*cap)->id_produs == id)
    {
        ELEM* t = *cap;
        *cap = (*cap)->urm;
        free(t);
        ok = 1;
    }
    else
    {
        for(p = (*cap) ; p->urm != NULL; p = p->urm)
        {
            q = p->urm;
            if(q->id_produs == id);
            elimina_succesor(p);
            ok = 1;
            break;
        }
    }
    if(ok == 0) printf("Produsul selectat nu exista in cos\n");
    return;

}
void mod_cant_cos(ELEM* cap,ELEM* cap2)
{
    ELEM *p,*p2;
    int id,ok = 0;
    printf("Ce id are produsul :\n");
    scanf("%d",&id);
    for(p = cap; p != NULL; p = p->urm)
    {
        for(p2 = cap2; p2 != NULL; p2 = p2->urm)
        {
            if(p2->id_produs == id && p2->id_produs == p->id_produs)
            {
                printf("Ce cantitate doriti :\n");
                scanf("%d",&p2->cant_produs);
                if(p2->cant_produs > p->cant_produs)
                {
                    printf("Ai ales o cantitate peste stock-ul magazinului\nCantitatea se va reduce la maximul valabil\n");
                    p2->cant_produs = p->cant_produs;
                }
                ok = 1;
            }
        }
    }
    if(ok == 0) printf("Nu exista produsul selectat in cos\n");
    return;
}
void afisare_cos(ELEM* cap)
{
    ELEM *p;
    int i;
    for(p = cap, i = 1; p != NULL ; p = p->urm, i++)
    {
        printf("Valoarile produsului %d sunt :\n",i);
        printf("Id : %d\n",p->id_produs);
        printf("Cantitate : %d\n",p->cant_produs);
        printf("Pret total produs: %f\n\n",p->pret_produs);
    }
    return;
}
void editare_cos(ELEM* cap,ELEM** cap2)
{
    int optiune = 0;
    while(1)
    {
        printf("\n** Meniu editare cos **\n");
        printf("1. Adauga produs\n");
        printf("2. Elimina produs\n");
        printf("3. Modificare cantitate produs\n");
        printf("4. Iesire (inapoi)\n");
        printf("5. Afisare cos cumparaturi\n");
        printf("Selectati optiunea: ");

        scanf("%d", &optiune);

        switch(optiune)
        {
        case 1:
            inserare_cos(cap, *cap2);
            break;
        case 2:
            eliminare_cos(cap2);
            break;
        case 3:
            mod_cant_cos(cap,*cap2);
            break;
        case 4:
            afisare_cos(*cap2);
            break;
        case 5:
            return;
        default:
            printf("Optiune invalida!\n");
        }
    }
}
