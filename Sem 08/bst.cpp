#include <iostream>

class BST {
	struct Node {
		int val;
		Node* left;
		Node* right;
		Node(int val, Node* left = nullptr, Node* right = nullptr)
			:val(val), left(left), right(right) {}
	};

	Node* root = nullptr;
	void freeReq(Node* node) {
		if (!node) return;

		freeReq(node->left);
		freeReq(node->right);
		delete node;
	}

	Node* insertReq(Node* node, int val) {
		if (!node) return new Node(val);

		if (val < node->val) node->left = insertReq(node->left, val);
		else if (val > node->val) node->right = insertReq(node->right, val);
		return node;
	}
	Node* rightMin(Node* node) {
		while (node && node->left) node = node->left;
		return node;
	}
	Node* eraseReq(Node* node, int val) {
		if (!node) return nullptr;

		if (val < node->val) node->left = eraseReq(node->left, val);
		else if (val > node->val) node->right = eraseReq(node->right, val);
		else {
			if (!node->left && !node->right) return nullptr;
			else if (!node->left) return node->right;
			else if (!node->right) return node->left;
			
			Node* rmn = rightMin(node->right);
			std::swap(node->val, rmn->val);
			node->right = eraseReq(node->right, rmn->val);
		}
		return node;
	}
	bool containsReq(const Node* node, int val) const {
		if (!node) return false;

		if (val == node->val) return true;
		else if (val < node->val) return containsReq(node->left, val);
		else return containsReq(node->right, val);
	}

	void preorderReq(const Node* node) const {
		if (!node) return;

		std::cout << node->val << " ";
		preorderReq(node->left);
		preorderReq(node->right);
	}
	void inorderReq(const Node* node) const {
		if (!node) return;

		inorderReq(node->left);
		std::cout << node->val << " ";
		inorderReq(node->right);
	}
	void postorderReq(const Node* node) const {
		if (!node) return;

		postorderReq(node->left);
		postorderReq(node->right);
		std::cout << node->val << " ";
	}
public:
	~BST() {
		freeReq(root);
	}

	bool insert(int val) {
		root = insertReq(root, val);
		return true;
	}

	bool erase(int val) {
		root = eraseReq(root, val);
		return true;
	}

	bool contains(int val) const {
		return containsReq(root, val);
	}

	void preorder() const {
		preorderReq(root);
		std::cout << std::endl;
	}

	void inorder() const {
		inorderReq(root);
		std::cout << std::endl;
	}

	void postorder() const {
		postorderReq(root);
		std::cout << std::endl;
	}
};


int main() {
	BST bst;
	bst.insert(8);
	bst.insert(3);
	bst.insert(10);
	bst.insert(1);
	bst.insert(6);
	bst.insert(14);
	bst.insert(4);
	bst.insert(5);
	bst.insert(7);
	bst.insert(13);

	bst.preorder();
	bst.inorder();
	bst.postorder();
}
