#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<easyx.h>
#pragma comment(lib,"ws2_32.lib")//链接ws2_32.lib库文件


struct pack_header
{
	int type;
	int size;
};


SOCKET creat_listen_socket(unsigned short port)
{
	//创建监听socket
	SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock == INVALID_SOCKET)
	{
		printf("socket error: %d\n");
		return -1;
	}

	//绑定端口和IP
	struct sockaddr_in local = { 0 };
	local.sin_family = AF_INET;
	local.sin_port = htons(8080);
	local.sin_addr.s_addr = inet_addr("0.0.0.0");
	if (-1 == bind(sock, (struct sockaddr*)&local, sizeof(local)))
	{
		printf("bind error: %d\n" );

		return -1;
	}


	//给socket开启监听属性
	if (-1 == listen(sock, 10))
	{
		printf("listen socket failed\n");
		return -1;

	}     

	return sock;

}

int main(int argc ,char* argv[])
{

	initgraph(1280, 800);


	//开启网络权限
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);

	//创建listen_socket
	SOCKET listen_socket = creat_listen_socket(8080);

	struct sockaddr_in client_addr;
	int socklen = sizeof(struct sockaddr_in);
	IMAGE img;

	while (true)
	{
		//等待客户端连接
		SOCKET client_socket = accept(listen_socket, (struct sockaddr*)&client_addr, &socklen);//客户端ip和端口

		if(INVALID_SOCKET== client_socket) continue;
		
		const char* ip = inet_ntoa(client_addr.sin_addr);
		unsigned short port = ntohs(client_addr.sin_port);
		printf("client connected! ip: %s ;port:%d\n", ip, port);


		//设置窗口标题
		char buff[128] = { 0 };	
		sprintf(buff, "%s:%d", ip, port);
		SetWindowTextA(GetHWnd(), buff);
		

		while (true)
		{
			//循环接受客户端发送数据
			struct pack_header hdr;
			int ret = recv(client_socket, (char*)&hdr, sizeof(hdr), 0);//接收包头并判断返回值
			if (ret <= 0)break;

			if (hdr.type == 0)
			{

			}
			else if (hdr.type == 1)//发送数据为图片
			{
				FILE* fp = fopen("s.jpg", "wb");//打开文件准备写入
				

				int size = hdr.size;//定义size还剩多少数据没有接收
				char buffer[4096] = { 0 };//创建buffer接收数据
				while (size > 0)
				{
					ret = recv(client_socket, buffer, size < 4096 ? size : 4096, 0);//循环接收数据到buffer,ret是实际接收数据大小
					if (ret <= 0)
					{
						if (nullptr != fp)
						fclose(fp);
						goto end;
					}
					size -= ret;//更新剩余数据大小
					if (nullptr != fp)
						fwrite(buffer, 1, ret, fp);//把buffer的1（照片）的数据，写ret大小的数据到文件fp中
				}

				if (nullptr != fp)
				fclose(fp);//发送完，关闭文件

			}

			//循环输出显示
			loadimage(&img, TEXT("s.jpg"), getwidth(), getheight());
			putimage(0, 0, &img);





		}
	end:

	closesocket(client_socket);//关闭客户端socket
	
	SetWindowTextA(GetHWnd(), "远程监控未连接");
	
	cleardevice();//清屏

	}


	return 0;

}