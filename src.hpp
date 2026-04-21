#include<algorithm>

void Init(int **&p,int n){//初始化，n为vector的个数,传入的p指向nullptr
	// Allocate array of int* for n vectors
	p = new int*[n];
	for(int i=0;i<n;++i) p[i] = nullptr;
}

void Add_element(int **&p,int x,int y){//在第x(1base)个vector后面添加一个元素y
	int idx = x - 1;
	int *a = p[idx];
	if(a == nullptr){
		int cap = 1;
		a = new int[2 + cap];
		a[0] = 0; // length
		a[1] = cap; // capacity
		p[idx] = a;
	}
	int len = a[0];
	int cap = a[1];
	if(len >= cap){
		int new_cap = cap << 1;
		if(new_cap <= 0) new_cap = cap + 1;
		int *b = new int[2 + new_cap];
		b[0] = len;
		b[1] = new_cap;
		for(int i=0;i<len;++i) b[2+i] = a[2+i];
		delete[] a;
		a = b;
		p[idx] = a;
		cap = new_cap;
	}
	a[2 + len] = y;
	a[0] = len + 1;
}

int Get_element(int **&p,int x,int k){//获取第x(1base)个vector中第k个(1-base)元素的值
	int *a = p[x-1];
	return a[2 + (k-1)];
}

void Clear(int **&p,int n){//回收空间
	for(int i=0;i<n;++i){
		if(p[i]){
			delete[] p[i];
			p[i] = nullptr;
		}
	}
	delete[] p;
	p = nullptr;
}
