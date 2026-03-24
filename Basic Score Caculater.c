//////////////////////////////////
//일시 : 2026 / 03 / 13
//이름 : ###
//과목 : 자료구조
//기타1: 2주차 실습
//기타2: 성적 계산 프로그램
//////////////////////////////////

#include <stdio.h>
#define MAX_NUM 10 //학생 수

struct student {
    char Name[20];
    int Sub[3];  //각 인덱스당 0은 국어, 1은 수학, 2는 영어
    char *Rank[3]; //문자열 저장을 위한 포인터 변수 정의
    float Average;
};

struct student Info[MAX_NUM]; //구조체 배열 선언(학생 순서)

void Put(int A, int B, char *C, float D){ //등급, 학점 로직(후술) 대입문
    Info[A].Rank[B] = C;
    Info[A].Average += D;
}

int main(){
    //학점, 평균 기준 정리
    int A_Line = MAX_NUM * 3 / 10;                //학생 전체 수에서 30%
    int Ap_Line = A_Line / 2;                     //A등급 기준의 절반(소수점 내림) 
    int B_Line = MAX_NUM * 7 / 10;                //학생 전체 수에서 70%
    int Bp_Line = A_Line + (B_Line - A_Line) / 2; //B등급 기준의 절반(소수점 내림)
    int Cp_Line = B_Line + (MAX_NUM * 1 / 10);    //학생 전체 수에서 80%
    int C_Line = Cp_Line + (MAX_NUM * 1 / 10);    //학생 전체 수에서 90%, 그 이후는 Fn

    printf("이름, 국어점수, 수학점수, 영어점수를 입력하세요.(띄어쓰기로 구분함)\n");
    for (int i = 0;i < MAX_NUM;i++){
        printf("%d번째 학생의 이름/국어/수학/영어: ", i+1);
        int result = scanf("%s %d %d %d", Info[i].Name, &Info[i].Sub[0], &Info[i].Sub[1], &Info[i].Sub[2]);
        //이름과 점수 3개 입력받기, scanf는 성공적으로 입력받은 데이터의 개수를 반환함
        if (result != 4) {
            printf("\n입력 형식이 잘못되었습니다. 다시 입력해주세요.");
            i--; //4개의 요소가 정상적으로 입력되었는지 체크, 만약 잘못되었다면 재입력을 위한 인덱스 감소
		}
		printf("\n");
        while (getchar() != '\n'); //버퍼에 남아있는 문자 제거
    }

    //등급, 평균학점 반목문
    for(int j = 0 ; j < MAX_NUM ; j++){ //점수 내는 학생

        Info[j].Average = 0; // 평균값 대입 전, 값 초기화.
        
        for(int i = 0 ; i < 3 ; i++){ //국수영 과목
            int Grade = 1; //순위 변수 선언
            for(int k = 0 ; k < MAX_NUM ; k++){ //비교할 학생들
                if(Info[j].Sub[i] <= Info[k].Sub[i] && j != k){
                    Grade++;
                //j번째 학생의 i과목 점수를 k번째 학생과 비교.
                //만약 k번째 학생이 높거나 동점자일 경우(자신의 점수 제외),  후순위로 내림(동점자의 경우는 비율 유지를 위해)
                }
            }

            //점수에 따른 등급과 학점 부여. 예)A등급의 컷트라인 내에서, 95점을 넘기면 A+ 부여
            if (Grade <= A_Line){
                if(Grade <= Ap_Line && Info[j].Sub[i] >= 95){
                    Put(j, i, "A+", 4.5);
                }else{ 
                    Put(j, i, "A", 4.0);
                }
            }else if(Grade <= B_Line){
                if(Grade <= Bp_Line && Info[j].Sub[i] >= 85){
                    Put(j, i, "B+", 3.5);
                }else{
                    Put(j, i, "B", 3.0);
                }
            }else if(Grade <= C_Line){
                if(Grade <= Cp_Line && Info[j].Sub[i] >= 75){
                    Put(j, i, "C+", 2.5);
                }else{
                    Put(j, i, "C", 2.0);
                }
            }else{
                Put(j, i, "Fn", 0);
            }
        }
    Info[j].Average /= 3; //최종적으로 합해진 최종 값을 평균 학점으로 변환
    }
  
    printf("이름\t국어\t수학\t영어\t평균\n");
    for (int i = 0 ; i < MAX_NUM ; i++){
        printf("%s\t%s\t%s\t%s\t%.1f\n", Info[i].Name, Info[i].Rank[0], Info[i].Rank[1], Info[i].Rank[2], Info[i].Average);
    }

    return 0;
}