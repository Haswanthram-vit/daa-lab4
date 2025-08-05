#include<iostream>
using namespace std;
 
int maxcross(int arr[],int left,int mid,int right,int &start,int &end)
{
	int sum=0;
	int leftsum=-999999;
	int lstart=mid;
	for(int i=mid;i>=left;i--)
	{
		sum+=arr[i];
		if(sum>leftsum)
		{
			leftsum=sum;
			lstart=i;
		}
	}
	sum=0;
	int rightsum=-999999;
	int rend=mid+1;
	for(int i=mid+1;i<=right;i++)
	{
		sum+=arr[i];
		if(sum>rightsum)
		{
			rightsum=sum;
			rend=i;
		}
	}
	start=lstart;
	end=rend;
	return leftsum+rightsum;
}
 
int maxsubarray(int arr[],int left,int right,int &start,int &end)
{
	if(left==right)
	{
		start=end=left;
		return arr[left];
	}
	int lstart,lend,rstart,rend,cstart,cend;
	int mid=(left+right)/2;
	int leftsum=maxsubarray(arr,left,mid,lstart,lend);
	int rightsum=maxsubarray(arr,mid+1,right,rstart,rend);
	int crosssum=maxcross(arr,left,mid,right,cstart,cend);
	if(leftsum>=rightsum && rightsum>=crosssum)
	{
		start=lstart;
		end=lend;
		return leftsum;
	}
 
	if(rightsum>=crosssum && rightsum>=leftsum)
	{
		start=rstart;
		end=rend;
		return rightsum;
	}
	else
	{
		start=cstart;
		end=cend;
		return crosssum;
	}
}
 
int main()
{
	int arr[]={-2,1,-3,4,-1,2,1,-5,4};
	int n=sizeof(arr)/sizeof(arr[0]);
	int start=0,end=0;
	int maxsum=maxsubarray(arr,0,n-1,start,end);
	for(int i=start;i<=end;i++)
	{
		cout<<arr[i]<<" ";
	}
	cout<<"\nSum = "<<maxsum;
}