// //
// // Created by liutongling on 2026/9/4.
// //
// #include <stdio.h>
// #include <stdlib.h>
// #define Secret 0
// #define Secret_5 1
// #define Secret_10 2
// #define interior 3
// #define True 1
// #define False 0
// enum FileType
// {
//     SECRET =Secret ,SECRET_5,SECRET_10,INTERIOR
// };
// typedef int Status;
//
// typedef struct CheckName
// {
//     char name[100];
//     Status t;
// }CheckName,*CheckPtr;
// typedef struct FileForJW
// {
//     int number;
//     char name[150];
//     char date[15];
//     enum FileType type;
//     CheckPtr head;
// }FileForJW, *FileForJWPtr;
// /* 全局链表头指针 */
// static FileForJW *head = NULL;
// /* 显示菜单 */
// void add_file();
// void display_menu1(void) {
//     printf("\n========================================\n");
//     printf("        省纪委文件管理系统 (主菜单)\n");
//     printf("========================================\n");
//     printf("1. 添加文件\n");
//     printf("2. 删除文件\n");
//     printf("3. 修改文件信息\n");
//     printf("4. 查询文件\n");
//     printf("5. 显示所有文件\n");
//     printf("6. 排序\n");
//     printf("7. 统计信息\n");
//     printf("8. 保存数据到文件\n");
//     printf("9. 从文件加载数据\n");
//     printf("0. 退出系统\n");
//     printf("========================================\n");
// }
//
// int main_start12(void) {
//     int choice;
//
//     /* 启动时自动加载数据 */
//     //load_from_file();
//
//     do {
//         display_menu();
//         printf("请输入您的选择 (0-9): ");
//         if (scanf("%d", &choice) != 1) {
//             //clear_input_buffer();
//             printf("无效输入，请重新输入。\n");
//             continue;
//         }
//         //clear_input_buffer();  // 清除输入缓冲区
//
//         switch (choice) {
//         case 1: add_file(); break;
//         // case 2: delete_student(); break;
//         // case 3: update_student(); break;
//         // case 4: find_student(); break;
//         // case 5: display_all_students(); break;
//         // case 6: sort_students(); break;
//         // case 7: show_statistics(); break;
//         // case 8: save_to_file(); break;
//         // case 9: load_from_file(); break;
//         case 0:
//             // printf("正在保存数据并退出...\n");
//             // save_to_file();
//             // free_list();
//             // printf("系统已退出。\n");
//             break;
//         default:
//             printf("无效选项，请重新选择。\n");
//         }
//     } while (choice != 0);
//
//     return 0;
// }
// int checkNum()
// {
//     FileForJWPtr Temp = head;
//     if (Temp==NULL)
//     {
//         return 0;
//     }
//     int count = 0;
//     while (Temp!=NULL)
//     {
//         Temp = Temp->head;
//         count++;
//     }
//     return count;
// }
// void add_file()
// {
//     int count = checkNum();
//     //先查看需要插入的编号
//     FileForJWPtr Temp = (FileForJWPtr)malloc(sizeof(FileForJW));
//     printf("请输入文件名称：\n");
//     scanf("%s",Temp->name);
//     printf("请输入打印日期");
//
//     scanf("%s",Temp->date);
//     printf("文件类型\n");
//     scanf("%d",Temp->type);
//     printf("请选择可查阅人！");
//
//
// }