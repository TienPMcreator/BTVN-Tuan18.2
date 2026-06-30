#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define MAX_TINH 11
#define VO_CUNG 1000000000  // 1e9 trong C

// Mảng tên tỉnh dạng hằng số toàn cục
const char* TEN_TINH[MAX_TINH] = { "HN", "TN", "BN", "BG", "UB", "HP", "HD", "HY", "PL", "HB", "ST" };

// Cấu trúc lưu trữ đồ thị giao thông dưới dạng ma trận kề
typedef struct {   
    int soDinh;
    int maTranKe[MAX_TINH][MAX_TINH];
} DoThiGiaoThong;

// Cấu trúc một cạnh (tuyến đường) trong đồ thị
typedef struct { 
    int u, v, ts; 
} TuyenDuong;

// Khởi tạo ma trận
void khoiTaoDoThi(DoThiGiaoThong *dt, int n) { 
    int i, j;
    dt->soDinh = n;
    for (i = 0; i < n; i++) {     
        for (j = 0; j < n; j++) {
            dt->maTranKe[i][j] = 0; 
        }
    }
}

// Thêm đường đi hai chiều giữa hai tỉnh
void themTuyenDuong(DoThiGiaoThong *dt, int u, int v, int trongSo) {
    dt->maTranKe[u][v] = trongSo;  
    dt->maTranKe[v][u] = trongSo; 
}

// In ma trận với định dạng căn lề (thay thế setw)
void hienThiMaTran(int matrix[MAX_TINH][MAX_TINH], int n) {
    int i, j;
    printf("%6s", " ");
    for (j = 0; j < n; j++) { 
        printf("%5s", TEN_TINH[j]); 
    }
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("%6s", TEN_TINH[i]);
        for (j = 0; j < n; j++) {
            printf("%5d", matrix[i][j]);
        }
        printf("\n");
    }   
}

// THUẬT TOÁN PRIM 
void giaiThuatPrim(DoThiGiaoThong *dt) {
    int n = dt->soDinh;
    bool daKetNap[MAX_TINH] = {false};  
    daKetNap[9] = true;  // Bắt đầu (HB có index là 9)

    // lưu trữ riêng cho cây khung thu được
    int maTranCayKhung[MAX_TINH][MAX_TINH] = {0}; 
    int luotQuet, i, j;

    printf("THUAT TOAN PRIM (Khoi hanh tu tinh Hoa Binh):\n");
    for (luotQuet = 0; luotQuet < n - 1; luotQuet++) { 
        int trongSoMin = VO_CUNG;
        int dinhU = -1, dinhV = -1;  

        for (i = 0; i < n; i++) {
            if (daKetNap[i]) {   
                for (j = 0; j < n; j++) {  
                    if (!daKetNap[j] && dt->maTranKe[i][j] > 0 && dt->maTranKe[i][j] < trongSoMin) { 
                        trongSoMin = dt->maTranKe[i][j];    
                        dinhU = i;
                        dinhV = j; 
                    }  
                } 
            }
        }
         
        if (dinhU != -1 && dinhV != -1) { 
            printf("-> Chon tuyen: %s - %s (%d)\n", TEN_TINH[dinhU], TEN_TINH[dinhV], trongSoMin);
            daKetNap[dinhV] = true;     
            
            // Cập nhật vào ma trận kề của cây khung
            maTranCayKhung[dinhU][dinhV] = trongSoMin; 
            maTranCayKhung[dinhV][dinhU] = trongSoMin;
        } else {
            break;  
        }
    }
    printf("\nMA TRAN DINH KE CAY KHUNG MIN (PHUONG PHAP PRIM):\n");
    hienThiMaTran(maTranCayKhung, n);
}

// THUẬT TOÁN KRUSKAL

// Hàm tìm gốc
int timGocTapHop(int tapCha[], int i) {
    return (tapCha[i] == -1) ? i : timGocTapHop(tapCha, tapCha[i]);  
}

// Hàm hoán vị tự viết cho C thay thế std::swap
void hoanViCanh(TuyenDuong *a, TuyenDuong *b) {
    TuyenDuong temp = *a;
    *a = *b;
    *b = temp;
}

void giaiThuatKruskal(DoThiGiaoThong *dt) {
    int n = dt->soDinh;
    int tongSoCanh = 0;
    TuyenDuong danhSachCanh[100]; 
    int maTranCayKhung[MAX_TINH][MAX_TINH] = {0}; 
    int tapCha[MAX_TINH];
    int i, j;

    // Trích xuất các cạnh
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) { 
            if (dt->maTranKe[i][j] > 0) {   
                danhSachCanh[tongSoCanh].u = i;
                danhSachCanh[tongSoCanh].v = j;
                danhSachCanh[tongSoCanh].ts = dt->maTranKe[i][j];
                tongSoCanh++;    
            } 
        }
    }

    // Sắp xếp danh sách các cạnh tăng dần theo trọng số
    for (i = 0; i < tongSoCanh - 1; i++) {   
        for (j = i + 1; j < tongSoCanh; j++) {
            if (danhSachCanh[i].ts > danhSachCanh[j].ts) {
                hoanViCanh(&danhSachCanh[i], &danhSachCanh[j]);  
            }
        }
    }

    printf("THUAT TOAN KRUSKAL - Danh sach canh sau khi sap xep:\n"); 
    for (i = 0; i < tongSoCanh; i++) {
        printf("%s-%s:%d%s", TEN_TINH[danhSachCanh[i].u], TEN_TINH[danhSachCanh[i].v], danhSachCanh[i].ts, ((i < tongSoCanh - 1) ? ", " : "\n\n"));
    }
    
    for (i = 0; i < n; i++) {
        tapCha[i] = -1; 
    }

    printf("Cac buoc phat trien cay khung:\n");
    for (i = 0; i < tongSoCanh; i++) {
        int gocU = timGocTapHop(tapCha, danhSachCanh[i].u);
        int gocV = timGocTapHop(tapCha, danhSachCanh[i].v);

        // Nếu hai đỉnh không cùng gốc thì không tạo
        if (gocU != gocV) {  
            printf("-> Them tuyen: %s - %s (%d)\n", TEN_TINH[danhSachCanh[i].u], TEN_TINH[danhSachCanh[i].v], danhSachCanh[i].ts); 
            
            // nhận cạnh này vào ma trận kề cây khung
            maTranCayKhung[danhSachCanh[i].u][danhSachCanh[i].v] = danhSachCanh[i].ts; 
            maTranCayKhung[danhSachCanh[i].v][danhSachCanh[i].u] = danhSachCanh[i].ts;
            
            // Hợp nhất 2 tập hợp lại với nhau
            tapCha[gocU] = gocV;            
        } 
    }

    // In ma trận 
    printf("\nMA TRAN DINH KE CAY KHUNG MIN (PHUONG PHAP KRUSKAL):\n");
    hienThiMaTran(maTranCayKhung, n);
}

int main() {
    int n = MAX_TINH;
    DoThiGiaoThong doThi; 
    int i;
    
    khoiTaoDoThi(&doThi, n);
    
    // từ slide bài tập
    int cacTuyenGiaoThong[][3] = { 
        {0, 6, 1}, {6, 7, 2}, {8, 7, 3}, {0, 8, 4}, {0, 9, 5},    
        {0, 10, 6},{0, 1, 7}, {0, 2, 8}, {2, 3, 9}, {3, 4, 10}, 
        {2, 4, 11}, {4, 5, 12}, {6, 5, 13}   
    };
    int soLuongTuyen = sizeof(cacTuyenGiaoThong) / sizeof(cacTuyenGiaoThong[0]);
    
    for(i = 0; i < soLuongTuyen; i++) { 
        themTuyenDuong(&doThi, cacTuyenGiaoThong[i][0], cacTuyenGiaoThong[i][1], cacTuyenGiaoThong[i][2]);
    }
    
    printf(" MA TRAN DO THI BAN DAU\n"); 

    hienThiMaTran(doThi.maTranKe, n);

    // tính toán và in kết quả ma trận kề cây khung
    giaiThuatPrim(&doThi);
    giaiThuatKruskal(&doThi);
    
    return 0;
}