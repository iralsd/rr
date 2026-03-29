#include <iostream>
#include <cstdio>
#include <string>
#include <vector>
#include <queue>
#include <stack>

using namespace std;

struct binary_node
{
	int value;
	binary_node* left = NULL;
	binary_node* right = NULL;

	binary_node(int value = 0)
	{
		this->value = value;
		this->left = NULL;
		this->right = NULL;
	}
};

struct Node
{
	int info = -1;
	Node* pred = NULL;
	Node* brat = NULL;
	Node* first = NULL;
};

void push(Node* Elem, string& s, int id, int data)
{
	if (id == s.size() - 1)
	{
		Elem->info = data;
	}
	if (s[id] == 'f')
	{
		if (Elem->first == NULL)
		{
			Node* Buf = new Node;
			Buf->pred = Elem;
			Elem->first = Buf;
		}
		push(Elem->first, s, id + 1, data);
	}
	if (s[id] == 'b')
	{
		if (Elem->brat == NULL)
		{
			Node* Buf = new Node;
			Buf->pred = Elem->pred;
			Elem->brat = Buf;
		}
		push(Elem->brat, s, id + 1, data);
	}
}

void show(Node* Elem, int level)
{
	for (int i = 0; i < level; i++)
	{
		cout << "     ";
	}
	cout << Elem->info << '\n';
	if (Elem->first != NULL)
	{
		show(Elem->first, level + 1);
	}
	if (Elem->brat != NULL)
	{
		show(Elem->brat, level);
	}
}


// поиск правой скобки, для левой скобки в позиции l
int finding_closing_parenthesis(string str, int l)
{
	int cnt = 0;

	for (int i = l; i < str.size(); i++)
	{
		if (str[i] == '(')
		{
			cnt++;
		}
		else if (str[i] == ')')
		{
			cnt--;
		}
		if (cnt == 0)
		{
			return i;
		}
	}
}


// рекурсивная функция создания дерева, через строку, команду, правую и левую границу
// правая и левая граница отвечают за рассматриваемую скобочную область
void made_tree(Node* Root, string str, string command, int l, int r)
{

	int value = 0;
	bool flag = false; // флаг, что value не пуст

	for (int i = l; i < r; i++)
	{
		if ('0' <= str[i] && str[i] <= '9')
		{
			value *= 10;
			value += str[i] - '0';
			flag = true;
		}


		// если встречаем ',', тогда обновляем команду, добавляя в неё 'b', чтобы остальные
		// значения записывались в роли братьев
		// 
		// при первом срабатывание в конце будет 'f', позднее добавим 'p', т.е. наше значение
		// запишется в роли первенца
		else if (str[i] == ',' && flag)
		{
			string new_command = command + "p";
			push(Root, new_command, 0, value);
			command += 'b';
			value = 0;
		}

		// если встречаем скобку, записываем значение и запускаем рекурсию
		// добавляем в команду для рекурсии 'f', чтобы все последующие значение, записывались
		// в качестве дочерних элементов для текущего
		else if (str[i] == '(')
		{
			if (l == 0) // если это самое первое число
			{
				string new_command = "p";
				push(Root, new_command, 0, value);
			}

			else
			{
				string new_command = command + "p";
				push(Root, new_command, 0, value);
			}

			// в данном месте new_command - команда для дочерних элементов
			// будет передана в качестве параметра comand в рекурсивном алгоритме
			string new_command = command + 'f';


			// найдем границы скобок.
			int l_bound = i;
			int r_bound = finding_closing_parenthesis(str, i);

			// запустим повторно рекурсию.
			made_tree(Root, str, new_command, ++l_bound, r_bound);

			flag = false; // обновим value, так как мы его записали
			i = r_bound + 1; // сместим i правее скобок, чтобы не повредить уже существующеие или не перезаписывать узлы
			command += 'b'; // добавим еще одну 'b', чтобы все дальнейшие узлы на этой глубине рекурсии выступали в роли брата для текущего
			value = 0; // сбрасываем значение
		}
	}


	// если мы какое-то значение не добавили внутри цикла, условие выполнится
	if (flag)
	{
		string new_command = command + "p";
		push(Root, new_command, 0, value);
	}
}


binary_node* translate(Node* node)
{
	binary_node* current = new binary_node(node->info);

	// сыновья выступают в роли левых узлов у бинарного дерева
	if (node->first != NULL)
	{
		current->left = translate(node->first);
	}
	// братья выступают в роли правых узлов у бинарного дерева
	if (node->brat != NULL)
	{
		current->right = translate(node->brat);
	}

	return current;
}

void print(binary_node* node, int lvl = 0)
{
	if (node->right != NULL)
	{
		print(node->right, lvl + 1);
	}
	for (int i = 0; i < lvl; i++)
	{
		cout << ' ';
	}
	cout << node->value << '\n';
	if (node->left != NULL)
	{
		print(node->left, lvl + 1);
	}
}


vector<int> BFS(binary_node* root)
{
	queue<binary_node*> q;
	q.push(root);
	vector<int> values;


	while (q.size() != 0)
	{
		binary_node* current = q.front();
		q.pop();

		values.push_back(current->value);

		if (current->left != NULL) 
		{
			q.push(current->left);
		}
		if (current->right != NULL)
		{
			q.push(current->right);
		}
	}

	return values;
}

//Урааааааааааааааааааа
int main()
{
	// p - предок
	// f - сын (уровень в дереве)
	// b - брат

	Node* Root = new Node;

	// Тесты
	// 9(8,7,6(5,4),3,2(1))
	// 1(2,3,4(5,6),7(8,9(10,11)),12)
	// 1(2,3(4),5)

	string str;
	cin >> str;

	made_tree(Root, str, "", 0, str.size());
	show(Root, 0);
	cout << '\n' << '\n';
	binary_node* head = translate(Root);
	print(head);


	vector<int> v = BFS(head);
	for (int i = 0; i < v.size(); ++i)
		cout << v[i] << ' ';
}