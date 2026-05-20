#include &lt;stdio.h&gt;
#include &lt;stdlib.h&gt;
#define MAX 3
// Node structure
struct Node {
int key;
struct Node *forward[MAX];
};
struct Node *Header;
// RANDOM LEVEL Function
int randomLevel() {
int level = 0;
while (rand() % 2 &amp;&amp; level &lt; MAX - 1) { // when rand() is even it stops, less probability of
rand() being even consecutively two times
level++;
}
return level;
}
// CREATE NODE Function
struct Node* createNode(int key) {
struct Node *p = (struct Node*) malloc(sizeof(struct Node));
p-&gt;key = key;
for (int i = 0; i &lt; MAX; i++) {
p-&gt;forward[i] = NULL;
}
return p;
}
// INSERT Function
void insert(int data) {
struct Node *update[MAX];
struct Node *x = Header;

for (int i = MAX - 1; i &gt;= 0; i--) {
while (x-&gt;forward[i] != NULL &amp;&amp; x-&gt;forward[i]-&gt;key &lt; data) {
x = x-&gt;forward[i];
}
update[i] = x;
}
x = x-&gt;forward[0];
// insert key , if not exists
if (x == NULL || x-&gt;key != data) {
struct Node *nn = createNode(data);
int level = randomLevel();
for (int i = 0; i &lt;= level; i++) {
nn-&gt;forward[i] = update[i]-&gt;forward[i];
update[i]-&gt;forward[i] = nn;
}
}
}
// DISPLAY Function
void display() {
printf(&quot;\nDisplayed Skip List :\n&quot;);
for (int i = MAX - 1; i &gt;= 0; i--) {
struct Node *x = Header-&gt;forward[i];
printf(&quot;Level %d: Header -&gt; &quot;, i);
while (x != NULL) {
printf(&quot;%d -&gt; &quot;, x-&gt;key);
x = x-&gt;forward[i];
}
printf(&quot;NULL\n&quot;);
}
}
// MAIN Function
int main() {
Header = createNode(-1);
insert(10);
insert(20);
insert(30);
insert(40);
insert(52);
display();
}