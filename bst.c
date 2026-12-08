#include "DS.h"

static int h_of(const Elm *p) { return p ? p->height : 0; }
static int len_of(const Elm *p) { return p ? p->len : 0; }

static void update(Elm *p)
{
        int hl = h_of(p->L), hr = h_of(p->R);
        p->height = 1 + (hl > hr ? hl : hr);
        p->len = 1 + len_of(p->L) + len_of(p->R);
}

static Elm *new_elm(int x)
{
        Elm *p = (Elm *)malloc(sizeof(Elm));
        p->x = x;
        p->height = 1;
        p->len = 1;
        p->L = NULL;
        p->R = NULL;
        return p;
}

static Elm *insert(Elm *p, int x)
{
        if (p == NULL)
                return new_elm(x);
        if (x < p->x)
                p->L = insert(p->L, x);
        else if (x > p->x)
                p->R = insert(p->R, x);
        else
                return p; 
        update(p);
        return p;
}

static Elm *find(Elm *p, int x)
{
        while (p != NULL) {
                if (x < p->x)
                        p = p->L;
                else if (x > p->x)
                        p = p->R;
                else
                        return p;
        }
        return NULL;
}

static Elm *min_node(Elm *p)
{
        while (p->L != NULL)
                p = p->L;
        return p;
}

static Elm *detach_min(Elm *p)
{
        if (p->L == NULL)
                return p->R;
        p->L = detach_min(p->L);
        update(p);
        return p;
}

static Elm *delete_node(Elm *p, int x)
{
        if (p == NULL)
                return NULL;
        if (x < p->x)
                p->L = delete_node(p->L, x);
        else if (x > p->x)
                p->R = delete_node(p->R, x);
        else {
                Elm *t = p;
                if (p->L == NULL) {
                        p = p->R;
                        free(t);
                        return p;
                }
                if (p->R == NULL) {
                        p = p->L;
                        free(t);
                        return p;
                }
                p = min_node(t->R);
                p->R = detach_min(t->R);
                p->L = t->L;
                free(t);
        }
        update(p);
        return p;
}

static void inorder(const Elm *p)
{
        if (p == NULL)
                return;
        inorder(p->L);
        printf("%d %d %d\n", p->x, p->len, p->height);
        inorder(p->R);
}
/*
  `ptree`-ийн зааж байгаа модонд `x` утгыг оруулна.
  Оруулахдаа хоёртын хайлтын модны зарчмаар оруулах бөгөөд оруулсан
  байрлалаас дээшхи өвөг эцгийн `len`, `height` утгууд өөрчлөгдөнө.
  Мод хоосон байсан бол `ptree->root` хаяг өөрчлөгдөж шинээр орсон оройг заана.
 */
void bs_put(BST *ptree, int x)
{
       ptree->root = insert(ptree->root, x);
}

/*
  `ptree`-ийн зааж байгаа модноос `x` утгыг хайн олдсон оройн `Elm*` хаягийг буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
  Мод дандаа ялгаатай элементүүд хадгална гэж үзэж болно.
 */
Elm *bs_get(const BST *ptree, int x)
{
        return find(ptree->root, x);
}

/*
  Устгах функц: ХХМноос `x` утгыг хайж олоод устгана.
  Олдохгүй бол юу ч хийхгүй.
 */
void bs_del(BST *ptree, int x)
{
        ptree->root = delete_node(ptree->root, x);
}

/*
  Хамгийн багыг устгах функц: ХХМноос хамгийг бага утгыг нь устгах функц.
  Устгасан утгыг буцаана.
 */
int bs_delMin(BST *ptree)
{
        Elm *m = min_node(ptree->root);
        int x = m->x;
        ptree->root = detach_min(ptree->root);
        free(m);
        return x;
}

/*
  ХХМыг inorder дарааллаар, нэг мөрөнд нэг утга хэвлэнэ.
 */
void bs_inorder(const BST *ptree)
{
        inorder(ptree->root);
}

/*
  ХХМноос `x` утгаас эрс бага буюу тэнцүү байх хэдэн орой байгааг олж буцаана.
  Өөрөөр хэлбэл хоёртын хайлтын модны утгуудыг өсөх дарааллаар байрлуулбал
  `x`-ийг оролцуулаад өмнө хэдэн тоо байх вэ? гэсэн үг.
  `x` утга заавал модонд байх албагүй.
 */
int bs_rank(const BST *ptree, int x)
{
        int r = 0;
        Elm *p = ptree->root;
        while (p != NULL) {
                if (x < p->x)
                        p = p->L;
                else if (x > p->x) {
                        r += len_of(p->L) + 1;
                        p = p->R;
                } else {
                        r += len_of(p->L) + 1;
                        break;
                }
        }
        return r;
}

/*
  ХХМноос `x` утгатай оройг хайж олоод, тухайн оройд суурилсан
  дэд модонд хэдэн орой байгааг олж буцаана.
  Олдохгүй бол -1-ийг буцаана.
 */
int bs_size(const BST *ptree, int x)
{
        Elm *p = find(ptree->root, x);
        return p ? p->len : -1;
}

/*
  XXMноос `x`-ээс бага буюу тэнцүү байх хамгийн их утгын `Elm *` хаягийг олж буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
 */
Elm *bs_floor(const BST *ptree, int x)
{
        Elm *p = ptree->root, *best = NULL;
        while (p != NULL) {
                if (x == p->x)
                        return p;
                if (x < p->x)
                        p = p->L;
                else {
                        best = p;
                        p = p->R;
                }
        }
        return best;
}

/*
  XXMноос `x`-ээс их буюу тэнцүү байх хамгийн бага утгын `Elm *` хаягийг олж буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
 */
Elm *bs_ceiling(const BST *ptree, int x)
{
        Elm *p = ptree->root, *best = NULL;
        while (p != NULL) {
                if (x == p->x)
                        return p;
                if (x > p->x)
                        p = p->R;
                else {
                        best = p;
                        p = p->L;
                }
        }
        return best;
}

/*
  ХХМноос `x` утгатай оройг хайж олоод, тухайн оройд суурилсан
  дэд модны өндөр хэд байгааг олж буцаана. Олдохгүй бол -1-ийг буцаана.
 */
int bs_height(const BST *ptree, int x)
{
        Elm *p = find(ptree->root, x);
        return p ? p->height : -1;
}
